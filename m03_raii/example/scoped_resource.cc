#include "example/scoped_resource.h"
#include <cstdio>

namespace example {
namespace {
int g_live = 0;  // file-local counter of live resources
}  // namespace

ScopedResource::ScopedResource(int id) : id_(id) {
  ++g_live;
  std::printf("acquire %d (live=%d)\n", id_, g_live);
}

ScopedResource::~ScopedResource() {
  --g_live;
  std::printf("release %d (live=%d)\n", id_, g_live);
}

int ScopedResource::LiveCount() { return g_live; }

}  // namespace example
