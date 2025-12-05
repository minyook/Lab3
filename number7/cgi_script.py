import sys
import os

# 1. 헤더 출력 (빈 줄 필수)
print("Content-Type: text/html; charset=utf-8\r\n\r\n")

# 2. HTML 내용 출력
print("<html><body>")
print("<h2>CGI Script Response</h2>")

# 3. 환경변수 확인 (Method 확인)
method = os.environ.get("REQUEST_METHOD", "UNKNOWN")
print(f"<p>Request Method: <b>{method}</b></p>")

# 4. POST 데이터 읽기
if method == "POST":
    try:
        # 환경변수에서 길이를 가져옴
        content_length = int(os.environ.get("CONTENT_LENGTH", 0))
        # 표준 입력(stdin)에서 바디를 읽음
        post_body = sys.stdin.read(content_length)
        
        print("<h3>Received Data:</h3>")
        print(f"<pre>{post_body}</pre>")
    except Exception as e:
        print(f"<p>Error reading POST data: {e}</p>")
else:
    print("<p>No POST data received.</p>")

print("</body></html>")