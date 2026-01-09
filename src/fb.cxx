module;
#include <fcntl.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
module display;
import std;
import types;

class Framebuffer : public Display {
public:
  void set_pixel(Position, Pixel) override;
  Pixel get_pixel(Position) override;
  Result<> open();
  Result<> cleanup();
  template <typename T> Framebuffer &operator=(T Other) = delete;

private:
  uint8_t *buf = nullptr;
};

Result<> Framebuffer::open() {
  const std::fs::path fbdev = "/dev/fb0";
  int fd = ::open(fbdev.c_str(), O_RDWR);
  if (fd < 0) {
    return Err(-1);
  }
  return {};
};
