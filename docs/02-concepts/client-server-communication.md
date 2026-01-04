# 🔄 Client-Server Communication

This guide explains how the ESP32 camera (client) sends images to the Raspberry Pi (server) using HTTP.

---

## 🤝 What Is Client-Server?

The **client-server model** is a way of organizing communication between devices:

```
┌─────────────────────────────────────────────────────────────┐
│                 CLIENT-SERVER MODEL                          │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   CLIENT                              SERVER                 │
│   ┌───────────┐                      ┌───────────┐          │
│   │           │                      │           │          │
│   │  Requests │  ────────────────▶  │  Listens  │          │
│   │  services │                      │  for      │          │
│   │           │  ◀────────────────  │  requests │          │
│   │  Receives │                      │           │          │
│   │  responses│                      │  Provides │          │
│   │           │                      │  services │          │
│   └───────────┘                      └───────────┘          │
│                                                              │
│   Examples:                                                  │
│   • Web browser (client) ↔ Website (server)                 │
│   • Email app (client) ↔ Email server                       │
│   • Our ESP32 (client) ↔ Raspberry Pi (server)              │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Roles in Our Project

| Device | Role | What It Does |
|--------|------|--------------|
| ESP32-C6 | Client | Captures images, sends them |
| Raspberry Pi 5 | Server | Receives images, saves them |

---

## 🌐 What Is HTTP?

**HTTP (Hypertext Transfer Protocol)** is the "language" that web browsers and servers use to communicate. It's also what our ESP32 uses to send images.

### HTTP Request-Response Cycle

```
┌─────────────────────────────────────────────────────────────┐
│                 HTTP COMMUNICATION                           │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   CLIENT (ESP32)                    SERVER (Raspberry Pi)    │
│                                                              │
│   1. "I want to send an image"                               │
│      │                                                       │
│      │  HTTP REQUEST                                         │
│      │  ┌─────────────────────────────────┐                 │
│      │  │ POST /upload HTTP/1.1          │                 │
│      │  │ Host: 192.168.4.1:5000         │                 │
│      │  │ Content-Type: multipart/form   │                 │
│      │  │                                │                 │
│      │  │ [image data...]               │                 │
│      │  └─────────────────────────────────┘                 │
│      │                                                       │
│      └──────────────────────────────────▶                   │
│                                                              │
│   2. Server processes request                                │
│      • Extracts image from request                           │
│      • Saves to captures/ folder                             │
│      • Prepares response                                     │
│                                                              │
│      ◀──────────────────────────────────┐                   │
│                                         │                    │
│                        HTTP RESPONSE    │                    │
│      ┌─────────────────────────────────┐│                    │
│      │ HTTP/1.1 200 OK                 ││                    │
│      │ Content-Type: application/json  ││                    │
│      │                                 ││                    │
│      │ {"success": true,               ││                    │
│      │  "filename": "capture_001.jpg"} ││                    │
│      └─────────────────────────────────┘│                    │
│                                                              │
│   3. Client receives confirmation                            │
│      • Knows image was saved                                 │
│      • Can take next picture                                 │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📨 HTTP Methods (Verbs)

HTTP has different **methods** for different actions:

| Method | Purpose | Example |
|--------|---------|---------|
| **GET** | Retrieve data | "Give me the list of images" |
| **POST** | Send data | "Here's a new image to save" |
| DELETE | Remove data | "Delete this image" |
| PUT | Update data | "Replace this image" |

### Our Server's Endpoints

```
┌─────────────────────────────────────────────────────────────┐
│                 OUR API ENDPOINTS                            │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   GET /                                                      │
│   ├── Purpose: Health check                                  │
│   └── Returns: Server status information                     │
│                                                              │
│   POST /upload                          ◀── Main endpoint   │
│   ├── Purpose: Upload an image                               │
│   ├── Input: Image file                                      │
│   └── Returns: Success status + filename                     │
│                                                              │
│   GET /captures                                              │
│   ├── Purpose: List saved images                             │
│   └── Returns: Array of filenames                            │
│                                                              │
│   POST /clear                                                │
│   ├── Purpose: Delete all images                             │
│   └── Returns: Number of files deleted                       │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📦 HTTP Request Structure

An HTTP request has several parts:

```
┌─────────────────────────────────────────────────────────────┐
│                 HTTP REQUEST ANATOMY                         │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ REQUEST LINE                                        │   │
│   │ POST /upload HTTP/1.1                               │   │
│   │  │     │       │                                    │   │
│   │  │     │       └── HTTP version                     │   │
│   │  │     └────────── Path (endpoint)                  │   │
│   │  └──────────────── Method (POST = send data)        │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ HEADERS                                             │   │
│   │ Host: 192.168.4.1:5000                              │   │
│   │ Content-Type: multipart/form-data; boundary=...     │   │
│   │ Content-Length: 45678                               │   │
│   │                                                     │   │
│   │ (Metadata about the request)                        │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ BODY                                                │   │
│   │                                                     │   │
│   │ --boundary                                          │   │
│   │ Content-Disposition: form-data; name="image";       │   │
│   │   filename="capture_1.jpg"                          │   │
│   │ Content-Type: image/jpeg                            │   │
│   │                                                     │   │
│   │ [Binary JPEG data...]                               │   │
│   │                                                     │   │
│   │ --boundary--                                        │   │
│   │                                                     │   │
│   │ (The actual data being sent)                        │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📤 Multipart Form Data

When sending files over HTTP, we use **multipart form data**. This format allows sending binary data (like images) along with text.

### Why Not Just Send Raw Bytes?

HTTP was designed for text. To send binary files, we need to:
1. Mark where the file starts and ends
2. Include metadata (filename, type)
3. Allow multiple files in one request

### Multipart Format Explained

```
┌─────────────────────────────────────────────────────────────┐
│                MULTIPART FORM DATA                           │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   Content-Type: multipart/form-data; boundary=----ESP32Cam   │
│                                                              │
│   ------ESP32Cam                        ◀── Boundary start  │
│   Content-Disposition: form-data; name="image";              │
│     filename="capture_1.jpg"            ◀── File info       │
│   Content-Type: image/jpeg              ◀── MIME type       │
│                                                              │
│   [JPEG binary data]                    ◀── Actual file     │
│   ÿØÿà JFIF    ÿâ  ICC_PROFILE...                          │
│   (not human-readable)                                       │
│                                                              │
│   ------ESP32Cam--                      ◀── Boundary end    │
│                                                              │
│   The boundary string separates different parts              │
│   The -- at the end signals "no more parts"                  │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### In Our ESP32 Code

```cpp
// Create the boundary string
String boundary = "----ESP32CamBoundary";

// Build the start of the body
String bodyStart = "--" + boundary + "\r\n";
bodyStart += "Content-Disposition: form-data; name=\"image\"; ";
bodyStart += "filename=\"capture_" + String(captureSequence) + ".jpg\"\r\n";
bodyStart += "Content-Type: image/jpeg\r\n\r\n";

// The image bytes go in the middle

// End marker
String bodyEnd = "\r\n--" + boundary + "--\r\n";
```

---

## 📥 HTTP Response Structure

The server responds with:

```
┌─────────────────────────────────────────────────────────────┐
│                HTTP RESPONSE ANATOMY                         │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ STATUS LINE                                         │   │
│   │ HTTP/1.1 200 OK                                     │   │
│   │           │   │                                     │   │
│   │           │   └── Status message                    │   │
│   │           └────── Status code                       │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ HEADERS                                             │   │
│   │ Content-Type: application/json                      │   │
│   │ Content-Length: 89                                  │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ BODY                                                │   │
│   │ {                                                   │   │
│   │   "success": true,                                  │   │
│   │   "filename": "capture_20260103_140522.jpg",        │   │
│   │   "size": 45678,                                    │   │
│   │   "message": "Image received successfully"          │   │
│   │ }                                                   │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### HTTP Status Codes

| Code | Meaning | Example |
|------|---------|---------|
| **200** | OK - Success | Image saved |
| **201** | Created | New resource made |
| **400** | Bad Request | Missing image field |
| **404** | Not Found | Wrong URL |
| **500** | Server Error | Server crashed |

### In Our ESP32 Code

```cpp
int httpResponseCode = http.POST(payload, totalLength);

if (httpResponseCode == 200 || httpResponseCode == 201) {
    // Success!
    String response = http.getString();  // Get JSON body
    Serial.println(response);
} else {
    // Error
    Serial.printf("Error: %d\n", httpResponseCode);
}
```

---

## 📋 JSON Responses

Our server responds with **JSON (JavaScript Object Notation)**, a structured text format:

```
┌─────────────────────────────────────────────────────────────┐
│                    JSON FORMAT                               │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   {                           ◀── Object starts with {      │
│     "success": true,          ◀── Key: value pair           │
│     "filename": "capture.jpg",◀── String value in quotes    │
│     "size": 45678,            ◀── Number value (no quotes)  │
│     "files": [                ◀── Array starts with [       │
│       "img1.jpg",                                           │
│       "img2.jpg"                                            │
│     ]                         ◀── Array ends with ]         │
│   }                           ◀── Object ends with }        │
│                                                              │
│   Rules:                                                     │
│   • Keys are always strings (in quotes)                      │
│   • Values can be: strings, numbers, true/false, null       │
│   • Commas separate items (except the last one)              │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Why JSON?

- Human-readable (unlike binary formats)
- Easy to parse in any programming language
- Universally supported
- Lightweight

---

## 🔄 Complete Communication Flow

Here's the full sequence when capturing an image:

```
┌─────────────────────────────────────────────────────────────┐
│             COMPLETE UPLOAD SEQUENCE                         │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ESP32                                   Raspberry Pi       │
│   ─────                                   ────────────       │
│                                                              │
│   1. User presses button                                     │
│      │                                                       │
│   2. Capture image from camera                               │
│      │                                                       │
│   3. Build HTTP request                                      │
│      │                                                       │
│   4. ────── TCP Connection ──────────▶                      │
│      │      (establish connection)                           │
│      │                                                       │
│   5. ────── HTTP POST /upload ───────▶                      │
│      │      + Headers                     │                  │
│      │      + Image data                  │                  │
│      │                                    │                  │
│      │                                    ▼                  │
│      │                             6. Flask receives         │
│      │                                request                │
│      │                                    │                  │
│      │                             7. Extract image          │
│      │                                from form data         │
│      │                                    │                  │
│      │                             8. Generate filename      │
│      │                                with timestamp         │
│      │                                    │                  │
│      │                             9. Save to disk           │
│      │                                    │                  │
│      │                             10. Build JSON            │
│      │                                 response              │
│      │                                    │                  │
│      ◀────── HTTP 200 OK ────────────────┘                  │
│      │       + JSON body                                     │
│      │                                                       │
│   11. Parse response                                         │
│       │                                                      │
│   12. Log success/failure                                    │
│       │                                                      │
│   13. Ready for next capture                                 │
│                                                              │
│   Total time: ~200-500ms                                     │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 🐍 Flask Server Explained

Flask is a Python framework that makes creating web servers easy:

```python
from flask import Flask, request, jsonify

app = Flask(__name__)  # Create the application

@app.route('/upload', methods=['POST'])  # Define endpoint
def upload_image():
    # Get the uploaded file
    file = request.files['image']
    
    # Save it
    file.save('captures/' + filename)
    
    # Return JSON response
    return jsonify({
        'success': True,
        'filename': filename
    })

# Start server on port 5000
app.run(host='0.0.0.0', port=5000)
```

### Key Flask Concepts

| Concept | Explanation |
|---------|-------------|
| `@app.route()` | Decorator that maps URL to function |
| `request.files` | Access uploaded files |
| `jsonify()` | Convert Python dict to JSON response |
| `host='0.0.0.0'` | Accept connections from any IP |

---

## ⚠️ Error Handling

Things can go wrong. Our code handles common errors:

### ESP32 Side

```cpp
// Check if WiFi is connected
if (WiFi.status() != WL_CONNECTED) {
    debugPrint("WiFi not connected!");
    return false;
}

// Check HTTP response
if (httpResponseCode > 0) {
    // Got a response (might be error like 400, 500)
    if (httpResponseCode == 200 || httpResponseCode == 201) {
        return true;  // Success!
    }
} else {
    // Connection failed entirely
    debugPrint(http.errorToString(httpResponseCode));
}
```

### Server Side

```python
@app.route('/upload', methods=['POST'])
def upload_image():
    # Check if image field exists
    if 'image' not in request.files:
        return jsonify({
            'success': False,
            'message': 'No image field in request'
        }), 400  # 400 = Bad Request
    
    # Check if file was selected
    if file.filename == '':
        return jsonify({
            'success': False,
            'message': 'No file selected'
        }), 400
```

---

## ⏱️ Timeouts

Network operations can hang. Timeouts prevent waiting forever:

```cpp
// ESP32 side
http.setTimeout(10000);  // 10 seconds max

// If server doesn't respond in 10 seconds, give up
```

---

## 🎯 Key Takeaways

1. **Client-Server model** — ESP32 requests, Pi serves

2. **HTTP is the protocol** — Standard web communication

3. **POST method sends data** — GET retrieves, POST sends

4. **Multipart form data** — Format for uploading files

5. **JSON responses** — Structured, readable response format

6. **Status codes indicate result** — 200=success, 400=bad request, 500=server error

7. **Error handling is essential** — Network issues happen

---

## 📚 Continue Learning

- **[Server Explained](../05-server-explained/)** — Deep dive into Flask code
- **[Firmware Explained](../04-firmware-explained/)** — Deep dive into ESP32 code
- **[API Endpoints](../05-server-explained/api-endpoints.md)** — Complete API reference

