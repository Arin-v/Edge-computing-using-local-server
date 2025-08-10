from flask import Flask, request, jsonify, render_template

app = Flask(__name__)

latest_data = {"distance": 0, "ir_detected": False}

@app.route('/')
def index():
    return render_template('graph.html')

@app.route('/upload', methods=['POST'])
def upload_data():
    data = request.get_json()
    if not data:
        return jsonify({"status": "error", "message": "No JSON received"}), 400

    global latest_data
    latest_data = data
    print(f"Data received: {data}")

    return jsonify({"status": "success"}), 200

@app.route('/data', methods=['GET'])
def get_data():
    return jsonify(latest_data)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5010)