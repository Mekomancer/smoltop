export module display;

import std;
import types;
export import :fb;

export {
  struct Position {
    size_t r, c;
  };
  struct Pixel {
    uint8_t red, grn, blu;
  };
  class Display {
  public:
    virtual void set_pixel(Position, Pixel) = 0;
    virtual Pixel get_pixel(Position) = 0; // optional
  };
}

