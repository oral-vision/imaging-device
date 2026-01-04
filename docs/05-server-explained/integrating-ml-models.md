# 🤖 Integrating ML Models

This guide explains how to add machine learning models to the server for oral cancer detection.

---

## 📍 Where to Add ML Code

In `app.py`, the `/upload` endpoint has a placeholder for ML integration:

```python
@app.route('/upload', methods=['POST'])
def upload_image():
    # ... file validation and saving ...
    
    file.save(filepath)
    
    # ▼▼▼ ADD ML CODE HERE ▼▼▼
    # Here you would integrate your ML model
    # Example:
    # result = ml_model.predict(filepath)
    # return jsonify({'success': True, 'filename': filename, 'prediction': result})
    # ▲▲▲ ADD ML CODE HERE ▲▲▲
    
    return jsonify({
        'success': True,
        'filename': filename,
        'size': file_size,
        'message': 'Image received and saved successfully'
    }), 200
```

---

## 🏗️ Basic Integration Pattern

### Step 1: Add Dependencies

Update `requirements.txt`:

```txt
Flask>=2.3.0
Werkzeug>=2.3.0

# ML Dependencies
Pillow>=10.0.0
numpy>=1.24.0
# Choose one framework:
tensorflow>=2.13.0
# OR
# torch>=2.0.0
# torchvision>=0.15.0
```

Install them:
```bash
pip install -r requirements.txt
```

### Step 2: Load Model at Startup

Add to the top of `app.py`:

```python
import os
from datetime import datetime
from flask import Flask, request, jsonify
from werkzeug.utils import secure_filename

# NEW: ML imports
import numpy as np
from PIL import Image
import tensorflow as tf  # or torch

app = Flask(__name__)

# Configuration
UPLOAD_FOLDER = ...
MODEL_PATH = 'models/oral_cancer_model.h5'  # Path to your model

# NEW: Load ML model at startup (runs once)
print("Loading ML model...")
model = tf.keras.models.load_model(MODEL_PATH)
print("Model loaded successfully!")
```

### Step 3: Create Prediction Function

Add a helper function:

```python
def predict_image(filepath):
    """
    Run ML prediction on an image.
    
    Args:
        filepath: Path to the saved image file
        
    Returns:
        dict with prediction results
    """
    # Load and preprocess image
    img = Image.open(filepath)
    img = img.resize((224, 224))  # Resize to model's expected input
    img_array = np.array(img) / 255.0  # Normalize to 0-1
    img_array = np.expand_dims(img_array, axis=0)  # Add batch dimension
    
    # Run prediction
    predictions = model.predict(img_array)
    
    # Interpret results (adjust based on your model)
    confidence = float(predictions[0][0])
    
    if confidence > 0.5:
        label = "suspicious"
        risk_level = "high"
    else:
        label = "normal"
        risk_level = "low"
    
    return {
        'label': label,
        'confidence': confidence,
        'risk_level': risk_level
    }
```

### Step 4: Update Upload Endpoint

Modify the `/upload` endpoint:

```python
@app.route('/upload', methods=['POST'])
def upload_image():
    # ... existing validation code ...
    
    if file:
        filename = generate_filename(file.filename)
        filepath = os.path.join(app.config['UPLOAD_FOLDER'], filename)
        file.save(filepath)
        file_size = os.path.getsize(filepath)
        
        print(f"Image saved: {filename}")
        
        # NEW: Run ML prediction
        try:
            prediction = predict_image(filepath)
            print(f"Prediction: {prediction}")
        except Exception as e:
            print(f"Prediction error: {e}")
            prediction = {'error': str(e)}
        
        # NEW: Return prediction with response
        return jsonify({
            'success': True,
            'filename': filename,
            'size': file_size,
            'message': 'Image analyzed successfully',
            'prediction': prediction  # NEW
        }), 200
```

---

## 📊 Complete Example: TensorFlow Model

Here's a complete example with TensorFlow/Keras:

```python
"""
Oral Cancer Detection Server with ML
"""

import os
from datetime import datetime
from flask import Flask, request, jsonify
from werkzeug.utils import secure_filename
import numpy as np
from PIL import Image
import tensorflow as tf

app = Flask(__name__)

# Configuration
UPLOAD_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'captures')
MODEL_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'models', 'model.h5')
ALLOWED_EXTENSIONS = {'jpg', 'jpeg', 'png'}
MAX_CONTENT_LENGTH = 16 * 1024 * 1024
IMAGE_SIZE = (224, 224)
CLASS_NAMES = ['normal', 'suspicious']

app.config['UPLOAD_FOLDER'] = UPLOAD_FOLDER
app.config['MAX_CONTENT_LENGTH'] = MAX_CONTENT_LENGTH

os.makedirs(UPLOAD_FOLDER, exist_ok=True)

# Load model
print("="*50)
print("Loading ML model...")
try:
    model = tf.keras.models.load_model(MODEL_PATH)
    model_loaded = True
    print("Model loaded successfully!")
except Exception as e:
    print(f"Warning: Could not load model: {e}")
    print("Server will run without ML predictions.")
    model_loaded = False
print("="*50)


def predict_image(filepath):
    """Run ML prediction on an image."""
    if not model_loaded:
        return {'error': 'Model not loaded'}
    
    # Load image
    img = Image.open(filepath).convert('RGB')
    
    # Preprocess
    img = img.resize(IMAGE_SIZE)
    img_array = np.array(img, dtype=np.float32) / 255.0
    img_array = np.expand_dims(img_array, axis=0)
    
    # Predict
    predictions = model.predict(img_array, verbose=0)
    
    # Get class and confidence
    class_idx = np.argmax(predictions[0])
    confidence = float(predictions[0][class_idx])
    label = CLASS_NAMES[class_idx]
    
    return {
        'label': label,
        'confidence': round(confidence, 4),
        'all_probabilities': {
            name: round(float(prob), 4) 
            for name, prob in zip(CLASS_NAMES, predictions[0])
        }
    }


@app.route('/upload', methods=['POST'])
def upload_image():
    if 'image' not in request.files:
        return jsonify({'success': False, 'message': 'No image field'}), 400
    
    file = request.files['image']
    if file.filename == '':
        return jsonify({'success': False, 'message': 'No file selected'}), 400
    
    # Save file
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S_%f')
    filename = f"capture_{timestamp}.jpg"
    filepath = os.path.join(app.config['UPLOAD_FOLDER'], filename)
    file.save(filepath)
    
    # Run prediction
    prediction = predict_image(filepath)
    
    # Log
    print(f"[{datetime.now()}] {filename}: {prediction.get('label', 'unknown')}")
    
    return jsonify({
        'success': True,
        'filename': filename,
        'prediction': prediction
    }), 200


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)
```

---

## 🔥 Complete Example: PyTorch Model

```python
"""
Oral Cancer Detection Server with PyTorch
"""

import os
from datetime import datetime
from flask import Flask, request, jsonify
from werkzeug.utils import secure_filename
import numpy as np
from PIL import Image
import torch
import torch.nn as nn
from torchvision import transforms, models

app = Flask(__name__)

# Configuration
UPLOAD_FOLDER = os.path.join(os.path.dirname(__file__), 'captures')
MODEL_PATH = os.path.join(os.path.dirname(__file__), 'models', 'model.pth')
CLASS_NAMES = ['normal', 'suspicious']
DEVICE = torch.device('cuda' if torch.cuda.is_available() else 'cpu')

app.config['UPLOAD_FOLDER'] = UPLOAD_FOLDER
os.makedirs(UPLOAD_FOLDER, exist_ok=True)

# Image transforms
transform = transforms.Compose([
    transforms.Resize((224, 224)),
    transforms.ToTensor(),
    transforms.Normalize(mean=[0.485, 0.456, 0.406], std=[0.229, 0.224, 0.225])
])

# Load model
print("Loading PyTorch model...")
try:
    model = models.resnet18(pretrained=False)
    model.fc = nn.Linear(model.fc.in_features, len(CLASS_NAMES))
    model.load_state_dict(torch.load(MODEL_PATH, map_location=DEVICE))
    model.to(DEVICE)
    model.eval()
    model_loaded = True
    print(f"Model loaded on {DEVICE}")
except Exception as e:
    print(f"Could not load model: {e}")
    model_loaded = False


def predict_image(filepath):
    """Run PyTorch prediction."""
    if not model_loaded:
        return {'error': 'Model not loaded'}
    
    # Load and transform
    img = Image.open(filepath).convert('RGB')
    img_tensor = transform(img).unsqueeze(0).to(DEVICE)
    
    # Predict
    with torch.no_grad():
        outputs = model(img_tensor)
        probabilities = torch.softmax(outputs, dim=1)[0]
    
    # Get results
    class_idx = torch.argmax(probabilities).item()
    confidence = probabilities[class_idx].item()
    
    return {
        'label': CLASS_NAMES[class_idx],
        'confidence': round(confidence, 4),
        'all_probabilities': {
            name: round(prob.item(), 4)
            for name, prob in zip(CLASS_NAMES, probabilities)
        }
    }


@app.route('/upload', methods=['POST'])
def upload_image():
    if 'image' not in request.files:
        return jsonify({'success': False, 'message': 'No image'}), 400
    
    file = request.files['image']
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S_%f')
    filename = f"capture_{timestamp}.jpg"
    filepath = os.path.join(app.config['UPLOAD_FOLDER'], filename)
    file.save(filepath)
    
    prediction = predict_image(filepath)
    
    return jsonify({
        'success': True,
        'filename': filename,
        'prediction': prediction
    }), 200


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)
```

---

## 📁 Model File Location

Create a `models` folder in the server directory:

```
server/
├── app.py
├── requirements.txt
├── models/                 ← Create this folder
│   └── model.h5           ← Put your model file here
├── captures/
└── ...
```

---

## ⚠️ Performance Considerations

### Memory Usage

ML models can be large. Monitor Raspberry Pi memory:

```bash
# Check memory usage
free -h

# Watch memory in real-time
watch -n 1 free -h
```

### First Prediction Delay

The first prediction may be slower as TensorFlow/PyTorch initializes. Subsequent predictions are faster.

### Optimization Tips

1. **Use TensorFlow Lite** for smaller, faster models:
   ```python
   interpreter = tf.lite.Interpreter(model_path="model.tflite")
   ```

2. **Quantize your model** to reduce size and speed up inference

3. **Batch predictions** if processing multiple images

4. **Consider async processing** for non-blocking uploads:
   ```python
   from threading import Thread
   
   def process_async(filepath):
       prediction = predict_image(filepath)
       # Save result to database or file
   
   Thread(target=process_async, args=(filepath,)).start()
   ```

---

## 📊 Response Format with Predictions

After integration, the `/upload` response will look like:

```json
{
  "success": true,
  "filename": "capture_20260103_140522_123456.jpg",
  "size": 45678,
  "message": "Image analyzed successfully",
  "prediction": {
    "label": "suspicious",
    "confidence": 0.8734,
    "all_probabilities": {
      "normal": 0.1266,
      "suspicious": 0.8734
    }
  }
}
```

---

## 🧪 Testing Without Real Model

For testing, create a mock prediction function:

```python
import random

def predict_image_mock(filepath):
    """Mock prediction for testing."""
    confidence = random.uniform(0.3, 0.9)
    label = "suspicious" if confidence > 0.5 else "normal"
    return {
        'label': label,
        'confidence': round(confidence, 4),
        'note': 'MOCK PREDICTION - NOT REAL'
    }
```

Use this while developing, then swap in the real model later.

---

## 📚 Next Steps

1. Train or obtain an oral cancer detection model
2. Test the model locally
3. Integrate using this guide
4. Test the complete system
5. Validate predictions with medical professionals

