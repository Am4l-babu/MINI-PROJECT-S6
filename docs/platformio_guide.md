# PlatformIO Quick Reference

## Common Commands

### Project Management

```bash
# Initialize new project
pio project init --board esp32dev

# List installed platforms
pio platform list

# Update platforms
pio platform update

# List boards
pio boards espressif32
```

### Building & Uploading

```bash
# Build project
pio run

# Upload firmware
pio run --target upload

# Clean build
pio run --target clean

# Build specific environment
pio run -e esp32dev

# Upload to specific port
pio run --target upload --upload-port COM3
```

### Monitoring

```bash
# Serial monitor
pio device monitor

# Monitor with specific baud rate
pio device monitor -b 115200

# Monitor with filters
pio device monitor --filter colorize --filter time

# ESP32 exception decoder
pio device monitor --filter esp32_exception_decoder

# List available ports
pio device list
```

### Library Management

```bash
# Search for library
pio lib search "DHT sensor"

# Install library
pio lib install "DHT sensor library"

# Install specific version
pio lib install "DHT sensor library@^1.4.4"

# Update libraries
pio lib update

# List installed libraries
pio lib list
```

### Testing

```bash
# Run all tests
pio test

# Run specific test
pio test -e esp32dev

# Verbose test output
pio test -v
```

### Advanced

```bash
# Check code (linter)
pio check

# Generate compilation database
pio run --target compiledb

# Show project configuration
pio project config

# Remote device managementpio remote device list
pio remote run --target upload
```

## VS Code Integration

### Keyboard Shortcuts

- **Build:** `Ctrl+Alt+B`
- **Upload:** `Ctrl+Alt+U`
- **Serial Monitor:** `Ctrl+Alt+S`
- **Clean:** `Ctrl+Alt+C`

### Tasks

Add to `.vscode/tasks.json`:

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "PlatformIO: Build",
            "type": "shell",
            "command": "pio run",
            "group": {
                "kind": "build",
                "isDefault": true
            }
        },
        {
            "label": "PlatformIO: Upload",
            "type": "shell",
            "command": "pio run --target upload"
        }
    ]
}
```

## Useful platformio.ini Settings

### Build Flags

```ini
build_flags =
    -DCORE_DEBUG_LEVEL=3        # Debug level
    -DBOARD_HAS_PSRAM           # Enable PSRAM
    -Os                         # Optimize for size
    -Wall                       # Enable all warnings
```

### Monitor Settings

```ini
monitor_speed = 115200
monitor_filters =
    esp32_exception_decoder     # Decode stack traces
    time                        # Add timestamps
    colorize                    # Color output
    log2file                    # Log to file
```

### Upload Settings

```ini
upload_speed = 921600
upload_port = COM3
upload_protocol = esptool
```

### OTA Settings

```ini
upload_protocol = espota
upload_port = 192.168.1.100
upload_flags =
    --port=3232
    --auth=password
```

## Troubleshooting

### Port Access Denied (Linux/Mac)

```bash
sudo usermod -a -G dialout $USER
# Logout and login
```

### Upload Failed

```bash
# Hold BOOT button during upload
# Or add to platformio.ini:
upload_resetmethod = nodemcu
```

### Library Not Found

```bash
pio lib install "Library Name"
# Or add to platformio.ini:
lib_deps = Library Name
```

### Out of Memory

```ini
# In platformio.ini:
board_build.partitions = huge_app.csv
board_build.flash_mode = qio
```

## Best Practices

1. **Use version control** - Commit `platformio.ini` and `src/`
2. **Don't commit** - `.pio/`, `.vscode/`, `build/`
3. **Pin library versions** - Use `^` for compatible updates
4. **Test before production** - Use `pio test`
5. **Use environments** - Separate dev/prod configurations
6. **Enable warnings** - Add `-Wall` to build_flags
7. **Document dependencies** - Comment why each library is needed

## Resources

- [PlatformIO Docs](https://docs.platformio.org/)
- [ESP32 Platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)
- [ESP8266 Platform](https://docs.platformio.org/en/latest/platforms/espressif8266.html)
- [Community Forum](https://community.platformio.org/)
