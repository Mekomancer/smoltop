export module scrape;
import std;
import types;
struct Stat {
  virtual Result<> collect() = 0;
};
struct NetStats : public Stat {
  size_t rx = 0;
  size_t tx = 0;
  Result<> collect() override;
};
struct DiskStats : public Stat {
  size_t read = 0;
  size_t write = 0;
  Result<> collect() override;
};
struct IoStats : public Stat {
  DiskStats disk;
  NetStats net;
  Result<> collect() override;
};
struct ZramStats : public Stat {
  size_t used = 0;
  size_t stored = 0;
  Result<> collect() override;
};
struct MemStats : public Stat {
  size_t total = 0;
  size_t free = 0;
  ZramStats zram;
  size_t tmpfs = 0;
  size_t cached = 0;
  Result<> collect() override;
};
export struct CpuStats: public Stat{
  float freq;
};
export struct SysStats: public Stat {
  MemStats mem;
  IoStats;
  Result<> collect() override;
};
