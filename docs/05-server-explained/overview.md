# 🖥️ Server Overview

This section explains the Raspberry Pi Flask server — the Python code that receives and stores images from the camera.

---

## 📁 File Structure

```
server/
├── app.py              ← Main Flask server (the heart)
├── requirements.txt    ← Python dependencies
├── setup_ap.sh         ← WiFi access point setup script
├── stop_ap.sh          ← Access point stop script
└── captures/           ← Where images are saved
```

### What Each File Does

| File | Purpose | When to Edit |
|------|---------|--------------|
| **app.py** | Receives images, saves them, provides API | When adding ML or changing behavior |
| **requirements.txt** | Lists Python packages needed | When adding dependencies |
| **setup_ap.sh** | Creates WiFi network | When changing network settings |
| **stop_ap.sh** | Stops WiFi network | Never (simple utility) |
| **captures/** | Folder where images are stored | Never (auto-managed) |

---

## 🌐 What the Server Does

```
┌─────────────────────────────────────────────────────────────────────┐
│                     SERVER RESPONSIBILITIES                          │
├─────────────────────────────────────────────────────────────────────┤
│                                                                      │
│   1. LISTEN FOR REQUESTS                                             │
│      • Runs on port 5000                                             │
│      • Accepts connections from any IP (0.0.0.0)                     │
│      • Waits for HTTP requests                                       │
│                                                                      │
│   2. RECEIVE IMAGES                                                  │
│      • POST /upload endpoint                                         │
│      • Extracts image from multipart form data                       │
│      • Validates file type                                           │
│                                                                      │
│   3. SAVE IMAGES                                                     │
│      • Generates unique filename with timestamp                      │
│      • Saves to captures/ directory                                  │
│      • Returns confirmation to client                                │
│                                                                      │
│   4. PROVIDE MANAGEMENT API                                          │
│      • List captured images                                          │
│      • Delete images                                                 │
│      • Health check endpoint                                         │
│                                                                      │
│   5. (FUTURE) RUN ML ANALYSIS                                        │
│      • Process images through cancer detection model                 │
│      • Return prediction results                                     │
│                                                                      │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 🔌 API Endpoints

The server provides these HTTP endpoints:

| Endpoint | Method | Purpose |
|----------|--------|---------|
| `/` | GET | Health check / status |
| `/upload` | POST | Receive and save images |
| `/captures` | GET | List all saved images |
| `/captures/<filename>` | DELETE | Delete specific image |
| `/clear` | POST | Delete all images |

### Quick Examples

```bash
# Check if server is running
curl http://192.168.4.1:5000/

# List saved images
curl http://192.168.4.1:5000/captures

# Upload an image (for testing)
curl -X POST -F "image=@photo.jpg" http://192.168.4.1:5000/upload

# Delete all images
curl -X POST http://192.168.4.1:5000/clear
```

---

## 📊 Request Flow

Here's what happens when an image arrives:

```
┌─────────────────────────────────────────────────────────────────────┐
│                      IMAGE UPLOAD FLOW                               │
├─────────────────────────────────────────────────────────────────────┤
│                                                                      │
│   ESP32 sends: POST /upload                                          │
│        │                                                             │
│        ▼                                                             │
│   ┌─────────────────────────────────────────────┐                   │
│   │  Flask receives request                      │                   │
│   └─────────────────────────────────────────────┘                   │
│        │                                                             │
│        ▼                                                             │
│   ┌─────────────────────────────────────────────┐                   │
│   │  Check: Is 'image' field present?           │                   │
│   │         ├── NO  → Return 400 error          │                   │
│   │         └── YES → Continue                  │                   │
│   └─────────────────────────────────────────────┘                   │
│        │                                                             │
│        ▼                                                             │
│   ┌─────────────────────────────────────────────┐                   │
│   │  Check: Is filename empty?                  │                   │
│   │         ├── YES → Return 400 error          │                   │
│   │         └── NO  → Continue                  │                   │
│   └─────────────────────────────────────────────┘                   │
│        │                                                             │
│        ▼                                                             │
│   ┌─────────────────────────────────────────────┐                   │
│   │  Generate filename:                         │                   │
│   │  capture_20260103_143022_123456.jpg        │                   │
│   │          │       │      │                   │                   │
│   │          │       │      └── Microseconds   │                   │
│   │          │       └── Time (HHMMSS)         │                   │
│   │          └── Date (YYYYMMDD)               │                   │
│   └─────────────────────────────────────────────┘                   │
│        │                                                             │
│        ▼                                                             │
│   ┌─────────────────────────────────────────────┐                   │
│   │  Save file to: captures/<filename>          │                   │
│   └─────────────────────────────────────────────┘                   │
│        │                                                             │
│        ▼                                                             │
│   ┌─────────────────────────────────────────────┐                   │
│   │  Return JSON response:                      │                   │
│   │  {                                          │                   │
│   │    "success": true,                         │                   │
│   │    "filename": "capture_...",               │                   │
│   │    "size": 45678                            │                   │
│   │  }                                          │                   │
│   └─────────────────────────────────────────────┘                   │
│                                                                      │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 📦 Dependencies

The server requires these Python packages (from `requirements.txt`):

| Package | Version | Purpose |
|---------|---------|---------|
| Flask | ≥2.3.0 | Web framework |
| Werkzeug | ≥2.3.0 | WSGI utilities (used by Flask) |

### Optional Packages (for ML)

```txt
# Uncomment as needed:
# Pillow>=10.0.0      # Image processing
# numpy>=1.24.0       # Numerical operations
# opencv-python>=4.8.0 # Computer vision
# tensorflow>=2.13.0  # ML framework option 1
# torch>=2.0.0        # ML framework option 2
```

---

## 🗂️ File Storage

Images are saved to `server/captures/`:

```
server/
└── captures/
    ├── capture_20260103_140522_123456.jpg
    ├── capture_20260103_140523_234567.jpg
    ├── capture_20260103_140524_345678.jpg
    └── ...
```

### Filename Format

```
capture_20260103_140522_123456.jpg
        │        │      │
        │        │      └── Microseconds (ensures uniqueness)
        │        └── Time: 14:05:22
        └── Date: 2026-01-03
```

### Why Timestamps?

- **Unique** — No filename collisions even at 2 captures/second
- **Sortable** — Files sort chronologically by name
- **Informative** — You know exactly when each image was taken

---

## 🔧 Configuration

Key settings are defined at the top of `app.py`:

```python
UPLOAD_FOLDER = 'captures'           # Where to save images
ALLOWED_EXTENSIONS = {'jpg', 'jpeg', 'png'}  # Allowed file types
MAX_CONTENT_LENGTH = 16 * 1024 * 1024  # 16MB max upload size
```

### Changing Settings

| Setting | Default | To Change |
|---------|---------|-----------|
| Save location | `captures/` | Edit `UPLOAD_FOLDER` |
| Max file size | 16 MB | Edit `MAX_CONTENT_LENGTH` |
| Allowed types | jpg, jpeg, png | Edit `ALLOWED_EXTENSIONS` |
| Port | 5000 | Edit `app.run(port=XXXX)` |

---

## 🚀 Running the Server

### Basic Start
```bash
cd server
python app.py
```

### What You'll See
```
============================================================
  Oral Cancer Detection - Image Receiver Server
============================================================

Captures will be saved to: /home/pi/server/captures

Endpoints:
  GET  /          - Health check
  POST /upload    - Upload image (multipart/form-data)
  GET  /captures  - List captured images
  POST /clear     - Clear all captures

============================================================

 * Running on all addresses (0.0.0.0)
 * Running on http://127.0.0.1:5000
 * Running on http://192.168.4.1:5000
```

### Running in Background

```bash
# Using nohup (keeps running after you log out)
nohup python app.py > server.log 2>&1 &

# Using screen (can reconnect later)
screen -S oralvision
python app.py
# Press Ctrl+A, then D to detach
# Reconnect with: screen -r oralvision
```

---

## 🔗 Integration Points

### Where to Add ML Model

In `app.py`, the `/upload` endpoint has a placeholder:

```python
# After saving the file
# Here you would integrate your ML model
# Example:
# result = ml_model.predict(filepath)
# return jsonify({'success': True, 'filename': filename, 'prediction': result})
```

See **[Integrating ML Models](integrating-ml-models.md)** for detailed instructions.

---

## 📚 Continue to Detailed Documentation

- **[app.py Walkthrough](app-py-walkthrough.md)** — Line-by-line code explanation
- **[API Endpoints](api-endpoints.md)** — Complete API reference
- **[Integrating ML Models](integrating-ml-models.md)** — Add cancer detection

