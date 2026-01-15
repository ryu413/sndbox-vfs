#include <iostream>
#include <string>
#include <vector>

#include "vfs_core.hpp"

#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            std::cerr << "Test faild : " << #cond << " at " << __FILE__ << " :  " << __LINE__      \
                      << std::endl;                                                                \
            return 1;                                                                              \
        }                                                                                          \
    } while (0)

class Test {
  public:
    using TestFunc = void (*)();

  private:
};