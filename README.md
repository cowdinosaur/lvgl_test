# LVGL Raspberry Pi Experiments

This project contains LVGL (Light and Versatile Graphics Library) experiments for Raspberry Pi deployment.

## Project Structure

```
LVGL_experiment_on_RPi/
├── CMakeLists.txt          # Main build configuration
├── lv_conf.h              # LVGL configuration file
├── src/
│   ├── main.c             # Application entry point
│   ├── app.c              # Application UI implementation
│   └── app.h              # Application header
├── lvgl/                  # LVGL library (to be cloned)
├── lv_drivers/            # LVGL drivers (to be cloned)
└── README.md              # This file
```

## Prerequisites

### On macOS (Development)
```bash
# Install build tools
brew install cmake sdl2

# Clone LVGL and drivers
git clone --recursive https://github.com/lvgl/lvgl.git
git clone https://github.com/lvgl/lv_drivers.git
```

### On Raspberry Pi (Deployment)
```bash
# Update system
sudo apt update && sudo apt upgrade

# Install build tools and dependencies
sudo apt install build-essential cmake libsdl2-dev

# Clone LVGL and drivers
git clone --recursive https://github.com/lvgl/lvgl.git
git clone https://github.com/lvgl/lv_drivers.git

# For direct framebuffer access (optional)
sudo apt install libdrm-dev libgbm-dev
```

## Build Instructions

### SDL Backend (Desktop Testing)
```bash
mkdir build
cd build
cmake ..
make
./lvgl_app
```

### Framebuffer Backend (Raspberry Pi)
1. Modify `lv_conf.h` to enable framebuffer support:
   ```c
   #define LV_USE_FBDEV 1
   #define LV_USE_SDL 0
   ```

2. Build and run:
```bash
mkdir build
cd build
cmake ..
make
sudo ./lvgl_app  # May need sudo for framebuffer access
```

## Deployment Options on Raspberry Pi

### 1. Direct Framebuffer Access
- **Pros**: Best performance, minimal overhead
- **Cons**: Requires root/sudo access, no compositor integration
- **Use**: Dedicated kiosk displays

### 2. SDL2 with X11
- **Pros**: Works within desktop environment, no special permissions
- **Cons**: Slight performance overhead
- **Use**: Desktop applications

### 3. SDL2 with KMS/DRM
- **Pros**: Hardware acceleration, no X11 required
- **Cons**: More complex setup
- **Use**: High-performance embedded displays

## Configuration

### Display Resolution
Edit `main.c` to change display resolution:
```c
disp_drv.hor_res = 800;  // Change width
disp_drv.ver_res = 480;  // Change height
```

### Framebuffer Device
For direct framebuffer access, you may need to specify the device:
```c
fbdev_set_device("/dev/fb1");  // For secondary display
```

## Features Demonstrated

- Button with click counter
- Slider with real-time value display
- Custom styling and colors
- Status bar
- Performance monitoring (enabled in config)

## Performance Tips for Raspberry Pi

1. **Use 16-bit color depth** (RGB565) instead of 32-bit
2. **Increase buffer size** for smoother animations
3. **Disable unused features** in `lv_conf.h`
4. **Use hardware acceleration** when available
5. **Optimize refresh rate** for your specific use case

## Troubleshooting

### Framebuffer Access Issues
- Make sure the user has permission to access `/dev/fb0`
- Try running with `sudo`
- Check if the framebuffer device exists: `ls /dev/fb*`

### SDL Issues
- Install SDL2 development packages
- Set `SDL_VIDEODRIVER` if needed: `export SDL_VIDEODRIVER=fbcon`

### Performance Issues
- Increase memory allocation in `lv_conf.h`
- Reduce animation complexity
- Use 16-bit color mode

## Resources

- [LVGL Documentation](https://docs.lvgl.io/)
- [LVGL GitHub](https://github.com/lvgl/lvgl)
- [Raspberry Pi Display Setup](https://www.raspberrypi.org/documentation/configuration/config-txt.md)

## License

This project follows the same license as LVGL.