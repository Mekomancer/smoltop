module;
#include <fcntl.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
module display;
import std;
import types;
import error;

constexpr auto bitscale(auto val, size_t cur, size_t target) -> decltype(val) {
  return (((2 * val * ((1 << target) - 1)) / ((1 << cur) - 1)) + 1) / 2;
}

export class Framebuffer : public Display {
public:
  Framebuffer();
  ~Framebuffer();

  void set_pixel(Position, Pixel) override;
  Pixel get_pixel(Position) override;

  template <typename T> Framebuffer &operator=(T Other) = delete;

private:
  uint8_t *buffer = nullptr;
  size_t to_offset(Position pos) {
    return (pos.r + (vinfo.yres - 1 - pos.c) * vinfo.xres) *
           vinfo.bits_per_pixel / 8;
  };
  fb_fix_screeninfo finfo;
  fb_var_screeninfo vinfo;
};

Framebuffer::Framebuffer() {
  const std::fs::path fbdev = "/dev/fb0";
  int fd = ::open(fbdev.c_str(), O_RDWR);
  if (fd < 0) throw_errno("Failed to open framebuffer device");
  if (ioctl(fd, FBIOGET_FSCREENINFO, &finfo) < 0)
    throw_errno("Failed to query framebuffer's fixed screen information");
  if (ioctl(fd, FBIOGET_VSCREENINFO, &vinfo) < 0)
    throw_errno("Failed to query framebuffer's variable screen information");
  void *ret =
      mmap(0, finfo.smem_len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (ret == MAP_FAILED) throw_errno("Failed to mmap framebuffer");
  buffer = reinterpret_cast<uint8_t *>(ret);
  if (close(fd) < 0) throw_errno("Failed to close framebuffer device");
};

Framebuffer::~Framebuffer() {
  if (munmap(buffer, finfo.smem_len) < 0)
    throw_errno("Failed to munmap framebuffer");
}

void Framebuffer::set_pixel(Position pos, Pixel pix) {
  *reinterpret_cast<uint16_t *>(buffer + to_offset(pos)) =
      bitscale<uint16_t>(pix.red, 8, vinfo.red.length) << vinfo.red.offset |
      bitscale<uint16_t>(pix.grn, 8, vinfo.green.length) << vinfo.green.offset |
      bitscale<uint16_t>(pix.blu, 8, vinfo.blue.length) << vinfo.blue.offset;
}
Pixel Framebuffer::get_pixel(Position pos) {
  const uint16_t raw_val =
      *reinterpret_cast<uint16_t *>(buffer + to_offset(pos));
  return Pixel{bitscale<uint8_t>((raw_val >> vinfo.red.offset) &&
                                     ((1 << vinfo.red.length) - 1),
                                 vinfo.red.length, 8),
               bitscale<uint8_t>((raw_val >> vinfo.green.offset) &&
                                     ((1 << vinfo.green.length) - 1),
                                 vinfo.green.length, 8),
               bitscale<uint8_t>((raw_val >> vinfo.blue.offset) &&
                                     ((1 << vinfo.blue.length) - 1),
                                 vinfo.blue.length, 8)};
}
