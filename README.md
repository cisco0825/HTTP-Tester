# HTTPTester

A cross-platform HTTP/HTTPS debug tool built with Qt Widgets and C++.

## Features

- **GET / POST Requests**: Send HTTP/HTTPS requests with full parameter support
- **Custom Headers**: Edit request headers with a key-value pair editor
- **Query Parameters**: Add URL query parameters visually
- **Request Body**: Support for raw body (JSON, XML, etc.) and form-encoded body
- **Response Viewer**: View response body in raw and pretty-printed JSON formats
- **Response Headers**: Inspect response headers
- **Status Information**: HTTP status code, response time, and body size
- **Log Saving**: Automatic log saving for every request, with manual save option
- **File Export**: Save response data to file
- **Timeout Handling**: Configurable request timeout (30s default)
- **Cross-Platform**: Works on Windows, macOS, and Linux

## Requirements

- Qt 6.x (Qt 5.15+ should also work with minor modifications)
- C++17 compatible compiler
- MinGW (Windows) or GCC/Clang (Linux/macOS)

## Building

### Using qmake (Recommended)

```bash
# Generate Makefile and build
qmake HTTPTester.pro
make          # Linux/macOS
mingw32-make  # Windows with MinGW
```

### Build Steps on Windows (MinGW + Qt)

1. Open Qt Command Prompt or set up PATH for qmake and mingw32-make
2. Navigate to the project directory
3. Run:
```cmd
qmake HTTPTester.pro
mingw32-make release
```

The compiled binary will be in the `bin/` directory.

## Project Structure

```
HTTPTester/
├── HTTPTester.pro      # Qt project file
├── .gitignore          # Git ignore rules
├── README.md           # This file
├── LICENSE             # MIT License
└── src/
    ├── main.cpp            # Application entry point
    ├── mainwindow.h/cpp    # Main window UI
    ├── httpclient.h/cpp    # HTTP/HTTPS client (QNetworkAccessManager)
    ├── parameditor.h/cpp   # Key-value parameter editor widget
    ├── responseviewer.h/cpp# Response display widget
    └── logmanager.h/cpp    # Log saving manager
```

## Usage

1. Launch the application
2. Select HTTP method (GET or POST) from the dropdown
3. Enter the target URL
4. Configure parameters, headers, and body as needed
5. Click **Send** or press Enter
6. View the response in the response panel

### Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `Ctrl+S` | Save response to file |
| `Ctrl+L` | Save log entry |
| `Ctrl+Shift+C` | Clear all fields |
| `Ctrl+Q` | Quit |
| `Enter` | Send request (when URL field is focused) |

## Testing Endpoint

You can test with public HTTP testing services:

- `https://httpbin.org/get` - GET request testing
- `https://httpbin.org/post` - POST request testing
- `https://jsonplaceholder.typicode.com/posts` - REST API testing

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.