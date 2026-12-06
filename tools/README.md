# Repository validation tools

## Web GCS JavaScript syntax check

The mobile Web GCS is served from `firmware/esp32/web/index.html`. Run this check from the repository root:

```bash
python tools/check_web_ui.py
```

It extracts the inline JavaScript and runs Node.js syntax validation. It does not perform browser, network, or flight-control testing.
