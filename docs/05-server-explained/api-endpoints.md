# 📡 API Endpoints Reference

This document provides a complete reference for all server API endpoints.

---

## 🌐 Base URL

```
http://192.168.4.1:5000
```

Replace `192.168.4.1` if you configured a different IP address for the Raspberry Pi.

---

## 📋 Endpoints Overview

| Method | Endpoint | Purpose |
|--------|----------|---------|
| GET | `/` | Health check |
| POST | `/upload` | Upload an image |
| GET | `/captures` | List saved images |
| DELETE | `/captures/<filename>` | Delete specific image |
| POST | `/clear` | Delete all images |

---

## 🏠 GET / — Health Check

Check if the server is running and get basic information.

### Request

```http
GET / HTTP/1.1
Host: 192.168.4.1:5000
```

### Response

```json
{
  "status": "running",
  "service": "Oral Cancer Detection - Image Receiver",
  "upload_endpoint": "/upload",
  "captures_folder": "/home/pi/server/captures"
}
```

### Status Codes

| Code | Meaning |
|------|---------|
| 200 | Server is running |

### Example

```bash
curl http://192.168.4.1:5000/
```

---

## 📤 POST /upload — Upload Image

Upload an image to the server. This is the main endpoint used by the ESP32 camera.

### Request

```http
POST /upload HTTP/1.1
Host: 192.168.4.1:5000
Content-Type: multipart/form-data; boundary=----boundary

------boundary
Content-Disposition: form-data; name="image"; filename="capture.jpg"
Content-Type: image/jpeg

[binary JPEG data]
------boundary--
```

### Request Parameters

| Parameter | Location | Required | Description |
|-----------|----------|----------|-------------|
| `image` | Body (form-data) | Yes | The image file to upload |

### Response (Success)

```json
{
  "success": true,
  "filename": "capture_20260103_140522_123456.jpg",
  "size": 45678,
  "message": "Image received and saved successfully"
}
```

### Response (Error - Missing Field)

```json
{
  "success": false,
  "message": "No image field in request"
}
```

### Response (Error - Empty Filename)

```json
{
  "success": false,
  "message": "No file selected"
}
```

### Status Codes

| Code | Meaning |
|------|---------|
| 200 | Image saved successfully |
| 400 | Bad request (missing image or filename) |
| 413 | File too large (exceeds 16MB) |
| 500 | Server error |

### Examples

**Using curl:**
```bash
# Upload a file
curl -X POST -F "image=@photo.jpg" http://192.168.4.1:5000/upload

# With verbose output
curl -v -X POST -F "image=@photo.jpg" http://192.168.4.1:5000/upload
```

**Using Python:**
```python
import requests

url = "http://192.168.4.1:5000/upload"
files = {"image": open("photo.jpg", "rb")}
response = requests.post(url, files=files)
print(response.json())
```

**Using JavaScript (fetch):**
```javascript
const formData = new FormData();
formData.append('image', fileInput.files[0]);

fetch('http://192.168.4.1:5000/upload', {
  method: 'POST',
  body: formData
})
.then(response => response.json())
.then(data => console.log(data));
```

---

## 📋 GET /captures — List Images

Get a list of all captured images.

### Request

```http
GET /captures HTTP/1.1
Host: 192.168.4.1:5000
```

### Response (Success)

```json
{
  "success": true,
  "count": 42,
  "files": [
    "capture_20260103_143522_999999.jpg",
    "capture_20260103_143522_888888.jpg",
    "capture_20260103_143521_777777.jpg",
    ...
  ]
}
```

### Response Fields

| Field | Type | Description |
|-------|------|-------------|
| `success` | boolean | Whether the request succeeded |
| `count` | integer | Total number of images |
| `files` | array | List of filenames (max 100) |

### Notes

- Files are sorted newest first (reverse chronological)
- Maximum 100 files returned per request
- Only returns files with allowed extensions (jpg, jpeg, png)

### Status Codes

| Code | Meaning |
|------|---------|
| 200 | Success |
| 500 | Server error (e.g., can't read directory) |

### Example

```bash
curl http://192.168.4.1:5000/captures
```

---

## 🗑️ DELETE /captures/<filename> — Delete Image

Delete a specific captured image.

### Request

```http
DELETE /captures/capture_20260103_140522_123456.jpg HTTP/1.1
Host: 192.168.4.1:5000
```

### URL Parameters

| Parameter | Description |
|-----------|-------------|
| `filename` | The exact filename to delete |

### Response (Success)

```json
{
  "success": true,
  "message": "Deleted capture_20260103_140522_123456.jpg"
}
```

### Response (File Not Found)

```json
{
  "success": false,
  "message": "File not found"
}
```

### Status Codes

| Code | Meaning |
|------|---------|
| 200 | File deleted successfully |
| 404 | File not found |
| 500 | Server error |

### Example

```bash
curl -X DELETE http://192.168.4.1:5000/captures/capture_20260103_140522_123456.jpg
```

### Security Note

The filename is sanitized using `secure_filename()` to prevent path traversal attacks.

---

## 🧹 POST /clear — Delete All Images

Delete all captured images at once.

### Request

```http
POST /clear HTTP/1.1
Host: 192.168.4.1:5000
```

### Response (Success)

```json
{
  "success": true,
  "message": "Deleted 42 files"
}
```

### Status Codes

| Code | Meaning |
|------|---------|
| 200 | Files deleted (or no files to delete) |
| 500 | Server error |

### Example

```bash
curl -X POST http://192.168.4.1:5000/clear
```

### Caution

⚠️ This operation is **irreversible**. All images will be permanently deleted.

---

## 📦 Response Format

All endpoints return JSON responses with this general structure:

### Success Response

```json
{
  "success": true,
  "...": "additional fields specific to endpoint"
}
```

### Error Response

```json
{
  "success": false,
  "message": "Description of what went wrong"
}
```

---

## ⚠️ Error Handling

### Common Errors

| Scenario | Status | Response |
|----------|--------|----------|
| Missing image field | 400 | `{"success": false, "message": "No image field in request"}` |
| Empty filename | 400 | `{"success": false, "message": "No file selected"}` |
| File too large | 413 | Request rejected (no JSON response) |
| File not found | 404 | `{"success": false, "message": "File not found"}` |
| Server crash | 500 | `{"success": false, "message": "error details"}` |

### Handling Errors in Client Code

**ESP32 (C++):**
```cpp
int httpResponseCode = http.POST(payload, totalLength);
if (httpResponseCode == 200) {
    // Success
} else if (httpResponseCode == 400) {
    // Bad request - check your data
} else if (httpResponseCode < 0) {
    // Connection failed
}
```

**Python:**
```python
response = requests.post(url, files=files)
if response.status_code == 200:
    data = response.json()
    if data['success']:
        print(f"Saved as: {data['filename']}")
else:
    print(f"Error: {response.status_code}")
```

---

## 🔧 Testing the API

### Quick Health Check

```bash
curl http://192.168.4.1:5000/
```

### Test Image Upload

```bash
# Create a test image
echo "test" > test.jpg

# Upload it
curl -X POST -F "image=@test.jpg" http://192.168.4.1:5000/upload

# Clean up
rm test.jpg
```

### Complete Test Sequence

```bash
# 1. Check server status
curl http://192.168.4.1:5000/
echo ""

# 2. Upload an image
curl -X POST -F "image=@sample.jpg" http://192.168.4.1:5000/upload
echo ""

# 3. List images
curl http://192.168.4.1:5000/captures
echo ""

# 4. Clear all images
curl -X POST http://192.168.4.1:5000/clear
echo ""
```

---

## 📊 Rate Limits and Constraints

| Constraint | Value |
|------------|-------|
| Max file size | 16 MB |
| Allowed extensions | jpg, jpeg, png |
| Max files in list response | 100 |
| Concurrent connections | Handled by Flask (typically ~10-20) |

---

## 🔜 Future Endpoints

When ML integration is added, additional endpoints may include:

| Method | Endpoint | Purpose |
|--------|----------|---------|
| GET | `/captures/<filename>/analyze` | Run ML on specific image |
| GET | `/results` | List analysis results |
| GET | `/results/<id>` | Get specific analysis result |

