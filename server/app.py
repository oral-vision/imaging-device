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

app = Flask(__name__)

# Configuration
UPLOAD_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'captures')
ALLOWED_EXTENSIONS = {'jpg', 'jpeg', 'png'}
MAX_CONTENT_LENGTH = 16 * 1024 * 1024  # 16MB max file size

app.config['UPLOAD_FOLDER'] = UPLOAD_FOLDER
app.config['MAX_CONTENT_LENGTH'] = MAX_CONTENT_LENGTH

# Ensure upload directory exists
os.makedirs(UPLOAD_FOLDER, exist_ok=True)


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


@app.route('/')
def index():
    """Health check endpoint."""
    return jsonify({
        'status': 'running',
        'service': 'Oral Cancer Detection - Image Receiver',
        'upload_endpoint': '/upload',
        'captures_folder': UPLOAD_FOLDER
    })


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
        # return jsonify({'success': True, 'filename': filename, 'prediction': result})
        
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

