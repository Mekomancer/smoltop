import std;
import types;
import cmdline;
import display;

int main(int argc, char *argv[]) {
  if (quick_parse_args(argc, argv))
    return 0;
  shared_ptr<Display> disp = get_display();
  disp->set_pixel({0, 0}, {255, 255, 255});
}
