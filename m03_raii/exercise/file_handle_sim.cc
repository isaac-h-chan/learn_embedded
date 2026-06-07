// file_handle_sim.cc — TODOs.
#include "exercise/file_handle_sim.h"

namespace exercise {
namespace {
int g_open = 0;  // stands in for the OS file table
}  // namespace

FileHandleSim::FileHandleSim(int id) : id_(id) {
  // TODO: increment g_open ("open the file").
}

FileHandleSim::~FileHandleSim() {
  // TODO: decrement g_open ("close the file").
}

int FileHandleSim::OpenCount() { return g_open; }

}  // namespace exercise
