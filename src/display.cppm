export module display;

import std;
import types;

export {
  class Display;
  class Framebuffer;
  struct Position {
    size_t r, c;
  };
}

class Display {
public:
  struct Pixel {
    uint8_t red, grn, blu;
  };
  virtual void set_pixel(Position, Pixel) = 0;
  virtual Pixel get_pixel(Position) = 0; // optional
};
