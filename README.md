# Yate Caller Lookup Module

Minimal Yate module that queries a REST API to lookup caller names for incoming calls.

## Features

- Queries REST API: `http://host:port/api/{caller}/`
- Returns plain text caller name
- Sets `callername` parameter in call messages
- Logs errors when API is unreachable or returns non-200 status
- Configurable API URL and timeout

## Requirements

- Yate (with development headers)
- CMake 3.10+
- libcurl
- C++11 compiler

## Build

```bash
mkdir build
cd build
cmake ..
make
```

## Install

```bash
sudo make install
```

Or manually:
```bash
sudo cp callerlookup.yate /usr/lib/yate/
sudo cp contrib/callerlookup.conf.sample /etc/yate/callerlookup.conf
```

## Configuration

Edit `/etc/yate/callerlookup.conf` (or `${CMAKE_INSTALL_PREFIX}/etc/yate/callerlookup.conf`):

```ini
[general]
; REST API endpoint URL (without trailing slash)
; The caller number will be appended: http://host:port/api/{caller}/
api_url=http://localhost:8080/api

; Request timeout in milliseconds
timeout=3000

; Handler priority (lower = earlier, default 90)
priority=90
```

The module will append the caller number and trailing slash to the URL:
`http://localhost:8080/api/1234567890/`

## Testing

1. Restart Yate:
```bash
sudo systemctl restart yate
```

2. Check module loaded:
```bash
# In rmanager
status callerlookup
```

3. Enable debug:
```bash
# In rmanager
debug level callerlookup 10
```

4. Make a test call and check logs:
```bash
tail -f /var/log/yate.log | grep -i callerlookup
```

## API Response

The API should return plain text with HTTP 200 status:

```
John Doe
```

Any other status code or connection error will be logged and the callername will not be modified.

## Uninstall

```bash
sudo rm /usr/lib/yate/callerlookup.yate
sudo rm /etc/yate/callerlookup.conf
```

## Credits

This project was set up with the help of [Amazon Q Developer](https://aws.amazon.com/q/developer/).

## License

MIT License - see [LICENSE](LICENSE) file for details.
