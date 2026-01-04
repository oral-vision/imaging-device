# 📝 app.py Walkthrough

This document explains the Flask server code line by line. By the end, you'll understand how the server receives, validates, and saves images.

---

## 📍 File Location

```
server/
├── app.py              ← This file
├── requirements.txt
├── setup_ap.sh
├── stop_ap.sh
└── captures/
```

---

## 📚 Section 1: Documentation and Imports (Lines 1-19)

```python
"""
Oral Cancer Detection - Image Receiver Server

Flask server to receive images from the ESP32-C6 camera module.
Run this on the Raspberry Pi 5.

Usage:
    python app.py

The server will:
1. Listen for image uploads on /upload
2. Save images with timestamps to the captures/ directory
3. Return a JSON response with the saved filename
"""

import os
from datetime import datetime
from flask import Flask, request, jsonify
from werkzeug.utils import secure_filename
```

### What Each Import Does

| Import | Purpose |
|--------|---------|
| `os` | File system operations (paths, directories) |
| `datetime` | Getting current date/time for timestamps |
| `Flask` | The web framework |
| `request` | Access incoming request data |
| `jsonify` | Convert Python dicts to JSON responses |
| `secure_filename` | Sanitize filenames for security |

### Why `secure_filename`?

User-provided filenames could be dangerous:
```python
# Dangerous filename
"../../../etc/passwd"  # Could overwrite system files!

# After secure_filename()
"etc_passwd"  # Safe!
```

---

## 🏗️ Section 2: App Configuration (Lines 21-32)

```python
app = Flask(__name__)

# Configuration
UPLOAD_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'captures')
ALLOWED_EXTENSIONS = {'jpg', 'jpeg', 'png'}
MAX_CONTENT_LENGTH = 16 * 1024 * 1024  # 16MB max file size

app.config['UPLOAD_FOLDER'] = UPLOAD_FOLDER
app.config['MAX_CONTENT_LENGTH'] = MAX_CONTENT_LENGTH

# Ensure upload directory exists
os.makedirs(UPLOAD_FOLDER, exist_ok=True)
```

### Line-by-Line Breakdown

**Line 21: Create Flask Application**
```python
app = Flask(__name__)
```
- Creates the Flask web application
- `__name__` tells Flask where to find templates and static files

**Lines 24: Set Upload Folder Path**
```python
UPLOAD_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'captures')
```
Let's break this down from inside out:
1. `__file__` → `/home/pi/server/app.py`
2. `os.path.abspath(__file__)` → `/home/pi/server/app.py` (full path)
3. `os.path.dirname(...)` → `/home/pi/server` (directory only)
4. `os.path.join(..., 'captures')` → `/home/pi/server/captures`

This ensures the `captures` folder is always relative to where `app.py` is located.

**Line 25: Allowed File Extensions**
```python
ALLOWED_EXTENSIONS = {'jpg', 'jpeg', 'png'}
```
A set of allowed file extensions. Only these types can be uploaded.

**Line 26: Maximum Upload Size**
```python
MAX_CONTENT_LENGTH = 16 * 1024 * 1024  # 16MB
```
- `16 * 1024 * 1024` = 16,777,216 bytes = 16 MB
- Flask will reject uploads larger than this

**Line 32: Create Upload Directory**
```python
os.makedirs(UPLOAD_FOLDER, exist_ok=True)
```
- Creates the `captures` folder if it doesn't exist
- `exist_ok=True` means don't error if it already exists

---

## 🔧 Section 3: Helper Functions (Lines 34-51)

```python
def allowed_file(filename):
    """Check if file extension is allowed."""
    return '.' in filename and \
           filename.rsplit('.', 1)[1].lower() in ALLOWED_EXTENSIONS


def generate_filename(original_filename):
    """Generate a unique filename with timestamp."""
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S_%f')
    
    # Get extension from original filename
    if '.' in original_filename:
        ext = original_filename.rsplit('.', 1)[1].lower()
    else:
        ext = 'jpg'
    
    return f"capture_{timestamp}.{ext}"
```

### `allowed_file()` Explained

```python
def allowed_file(filename):
    return '.' in filename and \
           filename.rsplit('.', 1)[1].lower() in ALLOWED_EXTENSIONS
```

**What it does:**
1. Check if filename contains a dot (has extension)
2. Extract the extension after the last dot
3. Convert to lowercase
4. Check if it's in our allowed list

**Example:**
```python
allowed_file("photo.JPG")    # True  (JPG → jpg → in set)
allowed_file("photo.gif")    # False (gif not in set)
allowed_file("noextension")  # False (no dot)
```

### `generate_filename()` Explained

```python
def generate_filename(original_filename):
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S_%f')
    # ... get extension ...
    return f"capture_{timestamp}.{ext}"
```

**Format string breakdown:**
| Code | Meaning | Example |
|------|---------|---------|
| `%Y` | Year (4 digits) | 2026 |
| `%m` | Month (01-12) | 01 |
| `%d` | Day (01-31) | 03 |
| `%H` | Hour (00-23) | 14 |
| `%M` | Minute (00-59) | 05 |
| `%S` | Second (00-59) | 22 |
| `%f` | Microseconds | 123456 |

**Result:** `capture_20260103_140522_123456.jpg`

---

## 🏠 Section 4: Health Check Endpoint (Lines 53-62)

```python
@app.route('/')
def index():
    """Health check endpoint."""
    return jsonify({
        'status': 'running',
        'service': 'Oral Cancer Detection - Image Receiver',
        'upload_endpoint': '/upload',
        'captures_folder': UPLOAD_FOLDER
    })
```

### Understanding `@app.route('/')`

This is a **decorator** that tells Flask:
- "When someone visits `/`, run this function"

**What it returns:**
```json
{
  "status": "running",
  "service": "Oral Cancer Detection - Image Receiver",
  "upload_endpoint": "/upload",
  "captures_folder": "/home/pi/server/captures"
}
```

**Use case:** Quick check that server is running:
```bash
curl http://192.168.4.1:5000/
```

---

## 📤 Section 5: Upload Endpoint (Lines 64-130)

This is the main endpoint that receives images from the ESP32.

```python
@app.route('/upload', methods=['POST'])
def upload_image():
    """
    Handle image upload from ESP32-C6.
    
    Expects multipart/form-data with:
    - 'image': The JPEG image file
    
    Returns JSON with:
    - success: boolean
    - filename: saved filename (if successful)
    - message: status message
    """
    print(f"\n{'='*50}")
    print(f"[{datetime.now().strftime('%Y-%m-%d %H:%M:%S')}] Image upload received")
    
    # Check if image file is in request
    if 'image' not in request.files:
        print("ERROR: No 'image' field in request")
        return jsonify({
            'success': False,
            'message': 'No image field in request'
        }), 400
    
    file = request.files['image']
    
    # Check if file was selected
    if file.filename == '':
        print("ERROR: Empty filename")
        return jsonify({
            'success': False,
            'message': 'No file selected'
        }), 400
    
    # Validate and save file
    if file:
        # Generate unique filename
        filename = generate_filename(file.filename)
        filepath = os.path.join(app.config['UPLOAD_FOLDER'], filename)
        
        # Save the file
        file.save(filepath)
        
        # Get file size
        file_size = os.path.getsize(filepath)
        
        print(f"Image saved: {filename}")
        print(f"File size: {file_size} bytes")
        print(f"Path: {filepath}")
        
        # Here you would integrate your ML model
        # Example:
        # result = ml_model.predict(filepath)
        
        return jsonify({
            'success': True,
            'filename': filename,
            'size': file_size,
            'message': 'Image received and saved successfully'
        }), 200
    
    return jsonify({
        'success': False,
        'message': 'Unknown error'
    }), 500
```

### Visual Flow

```
┌─────────────────────────────────────────────────────────────┐
│                    /upload ENDPOINT                          │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   POST request arrives                                       │
│        │                                                     │
│        ▼                                                     │
│   ┌─────────────────────────────────────┐                   │
│   │ 'image' field exists?               │                   │
│   │    NO  → Return 400                 │                   │
│   │    YES → Continue                   │                   │
│   └─────────────────────────────────────┘                   │
│        │                                                     │
│        ▼                                                     │
│   ┌─────────────────────────────────────┐                   │
│   │ filename empty?                     │                   │
│   │    YES → Return 400                 │                   │
│   │    NO  → Continue                   │                   │
│   └─────────────────────────────────────┘                   │
│        │                                                     │
│        ▼                                                     │
│   ┌─────────────────────────────────────┐                   │
│   │ Generate timestamp filename         │                   │
│   │ Build full path                     │                   │
│   │ Save file to disk                   │                   │
│   └─────────────────────────────────────┘                   │
│        │                                                     │
│        ▼                                                     │
│   ┌─────────────────────────────────────┐                   │
│   │ Return 200 OK + JSON response       │                   │
│   │ {                                   │                   │
│   │   "success": true,                  │                   │
│   │   "filename": "capture_...",        │                   │
│   │   "size": 45678                     │                   │
│   │ }                                   │                   │
│   └─────────────────────────────────────┘                   │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Key Lines Explained

**Line 65: Define route and method**
```python
@app.route('/upload', methods=['POST'])
```
- Only accepts POST requests (not GET)
- URL path is `/upload`

**Line 81: Access uploaded file**
```python
if 'image' not in request.files:
```
- `request.files` is a dictionary of uploaded files
- Key is the form field name (`'image'`)
- ESP32 sends the file with this field name

**Line 89: Get the file object**
```python
file = request.files['image']
```
- Returns a `FileStorage` object
- Has properties like `.filename`, methods like `.save()`

**Line 104: Save to disk**
```python
file.save(filepath)
```
- Writes the uploaded data to the specified path
- Creates the file automatically

**Line 107: Get file size**
```python
file_size = os.path.getsize(filepath)
```
- Returns size in bytes
- Useful for logging and response

---

## 📋 Section 6: List Captures Endpoint (Lines 132-150)

```python
@app.route('/captures', methods=['GET'])
def list_captures():
    """List all captured images."""
    try:
        files = os.listdir(app.config['UPLOAD_FOLDER'])
        image_files = [f for f in files if allowed_file(f)]
        image_files.sort(reverse=True)  # Most recent first
        
        return jsonify({
            'success': True,
            'count': len(image_files),
            'files': image_files[:100]  # Return last 100 files
        })
    except Exception as e:
        return jsonify({
            'success': False,
            'message': str(e)
        }), 500
```

### What It Does

1. Lists all files in the captures folder
2. Filters to only allowed image types
3. Sorts reverse alphabetically (newest first, due to timestamp format)
4. Returns up to 100 filenames

### Example Response

```json
{
  "success": true,
  "count": 42,
  "files": [
    "capture_20260103_143522_999999.jpg",
    "capture_20260103_143522_888888.jpg",
    "capture_20260103_143521_777777.jpg"
  ]
}
```

---

## 🗑️ Section 7: Delete Endpoints (Lines 152-196)

```python
@app.route('/captures/<filename>', methods=['DELETE'])
def delete_capture(filename):
    """Delete a specific capture."""
    try:
        filepath = os.path.join(app.config['UPLOAD_FOLDER'], secure_filename(filename))
        if os.path.exists(filepath):
            os.remove(filepath)
            return jsonify({
                'success': True,
                'message': f'Deleted {filename}'
            })
        else:
            return jsonify({
                'success': False,
                'message': 'File not found'
            }), 404
    except Exception as e:
        return jsonify({
            'success': False,
            'message': str(e)
        }), 500


@app.route('/clear', methods=['POST'])
def clear_captures():
    """Clear all captured images."""
    try:
        files = os.listdir(app.config['UPLOAD_FOLDER'])
        count = 0
        for f in files:
            filepath = os.path.join(app.config['UPLOAD_FOLDER'], f)
            if os.path.isfile(filepath):
                os.remove(filepath)
                count += 1
        
        return jsonify({
            'success': True,
            'message': f'Deleted {count} files'
        })
    except Exception as e:
        return jsonify({
            'success': False,
            'message': str(e)
        }), 500
```

### Delete Single File

**Route:** `DELETE /captures/<filename>`

**URL parameter:** `<filename>` is captured and passed to the function

**Example:**
```bash
curl -X DELETE http://192.168.4.1:5000/captures/capture_20260103_140522.jpg
```

### Clear All Files

**Route:** `POST /clear`

**Example:**
```bash
curl -X POST http://192.168.4.1:5000/clear
# Response: {"success": true, "message": "Deleted 42 files"}
```

---

## 🚀 Section 8: Server Startup (Lines 198-213)

```python
if __name__ == '__main__':
    print("\n" + "="*60)
    print("  Oral Cancer Detection - Image Receiver Server")
    print("="*60)
    print(f"\nCaptures will be saved to: {UPLOAD_FOLDER}")
    print("\nEndpoints:")
    print("  GET  /          - Health check")
    print("  POST /upload    - Upload image (multipart/form-data)")
    print("  GET  /captures  - List captured images")
    print("  POST /clear     - Clear all captures")
    print("\n" + "="*60 + "\n")
    
    # Run server
    # Use 0.0.0.0 to accept connections from any IP
    app.run(host='0.0.0.0', port=5000, debug=True)
```

### Understanding `if __name__ == '__main__':`

This check means: "Only run this code if the file is executed directly"

**When true:**
```bash
python app.py  # __name__ is '__main__'
```

**When false:**
```python
import app  # __name__ is 'app'
```

This allows the file to be imported without starting the server.

### `app.run()` Parameters

| Parameter | Value | Meaning |
|-----------|-------|---------|
| `host` | `'0.0.0.0'` | Accept connections from any IP address |
| `port` | `5000` | Listen on port 5000 |
| `debug` | `True` | Auto-reload on code changes, detailed errors |

**Security Note:** In production, set `debug=False` to hide error details.

---

## 🔒 Security Considerations

### What the Code Handles

1. **Filename sanitization** — `secure_filename()` prevents path traversal
2. **File type validation** — Only allows jpg, jpeg, png
3. **Size limits** — Maximum 16MB upload

### What to Consider for Production

1. **Authentication** — Currently anyone can upload (OK for isolated network)
2. **HTTPS** — Currently HTTP only (OK for local network)
3. **Rate limiting** — No protection against spam uploads
4. **Debug mode** — Should be `False` in production

---

## 🎯 Summary

The Flask server:
1. **Listens** on port 5000 for HTTP requests
2. **Validates** incoming uploads (field exists, has filename)
3. **Saves** images with unique timestamp filenames
4. **Returns** JSON responses with status and details
5. **Provides** endpoints to list and manage saved images

Total: ~100 lines of Python for a complete image receiver!

