#ifndef M03_SOLUTION_FILE_HANDLE_SIM_H_
#define M03_SOLUTION_FILE_HANDLE_SIM_H_
namespace solution {
class FileHandleSim {
 public:
  explicit FileHandleSim(int id);
  ~FileHandleSim();
  int id() const { return id_; }
  static int OpenCount();
 private:
  int id_;
};
}  // namespace solution
#endif  // M03_SOLUTION_FILE_HANDLE_SIM_H_
