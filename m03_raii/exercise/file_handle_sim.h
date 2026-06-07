// file_handle_sim.h — RAII handle simulation. Implement the ctor/dtor in the .cc.
#ifndef M03_EXERCISE_FILE_HANDLE_SIM_H_
#define M03_EXERCISE_FILE_HANDLE_SIM_H_

namespace exercise {

class FileHandleSim {
 public:
  // "Open": increment the global open count, remember id.
  explicit FileHandleSim(int id);

  // "Close": decrement the global open count.
  ~FileHandleSim();

  int id() const { return id_; }

  // Number of handles currently open. Tests expect this to balance back to 0.
  static int OpenCount();

 private:
  int id_;
};

}  // namespace exercise

#endif  // M03_EXERCISE_FILE_HANDLE_SIM_H_
