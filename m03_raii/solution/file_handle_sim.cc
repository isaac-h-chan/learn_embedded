#include "solution/file_handle_sim.h"
namespace solution {
namespace { int g_open = 0; }
FileHandleSim::FileHandleSim(int id) : id_(id) { ++g_open; }
FileHandleSim::~FileHandleSim() { --g_open; }
int FileHandleSim::OpenCount() { return g_open; }
}  // namespace solution
