module;
#include <linux/fb.h>
export module display;

import std;
import types;

export {
  class Display;
  class Framebuffer;
  struct Position {
    size_t r, c;
  };
  struct Pixel {
    uint8_t red, grn, blu;
  };
}

class Display {
public:
  virtual void set_pixel(Position, Pixel) = 0;
  virtual Pixel get_pixel(Position) = 0; // optional
};

class Framebuffer : public Display {
public:
  Framebuffer();
  ~Framebuffer();

  void set_pixel(Position, Pixel) override;
  Pixel get_pixel(Position) override;

  template <typename T> Framebuffer &operator=(T Other) = delete;

private:
  uint8_t *buffer = nullptr;
  size_t to_offset(Position pos);

  fb_fix_screeninfo finfo;
  fb_var_screeninfo vinfo;
};

export shared_ptr<Display> get_display() {
  shared_ptr<Display> ret;
  try {
    ret = std::make_shared<Framebuffer>();
  } catch (std::system_error err) {
    throw std::runtime_error("Failed to open display");
  };

  return ret;
};
