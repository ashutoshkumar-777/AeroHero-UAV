"""Extract and syntax-check the inline Web GCS JavaScript with Node.js."""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
HTML = ROOT / "firmware" / "esp32" / "web" / "index.html"

def main():
    if not HTML.is_file():
        print(f"ERROR: Web GCS file not found: {HTML}", file=sys.stderr)
        return 2
    node = shutil.which("node")
    if not node:
        print("ERROR: Node.js is required for Web GCS syntax validation.", file=sys.stderr)
        return 2
    source = HTML.read_text(encoding="utf-8")
    scripts = re.findall(r"<script\\b[^>]*>(.*?)</script\\s*>", source, flags=re.I | re.S)
    if len(scripts) != 1:
        print(f"ERROR: Expected exactly one inline script, found {len(scripts)}.", file=sys.stderr)
        return 2
    temp_path = None
    try:
        with tempfile.NamedTemporaryFile("w", suffix=".js", encoding="utf-8", delete=False) as temp:
            temp.write(scripts[0])
            temp_path = temp.name
        result = subprocess.run([node, "--check", temp_path], check=False)
        if result.returncode == 0:
            print("PASS: Web GCS inline JavaScript syntax is valid.")
        return result.returncode
    finally:
        if temp_path:
            Path(temp_path).unlink(missing_ok=True)

if __name__ == "__main__":
    raise SystemExit(main())
