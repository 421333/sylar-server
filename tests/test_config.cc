#include "config.h"
#include <cassert>
#include <vector>

int main() {
    ConfigVar<int> cfg_int("int",42,"test int");
    assert(cfg_int.toString() == "42");
    cfg_int.fromString("24");
    assert(cfg_int.getValue() == 24);   

    ConfigVar<float> cfg_float("float",2.3,"test float");
    std::cout << cfg_float.toString() << std::endl;
    cfg_float.fromString("3.2");
    std::cout << cfg_float.getValue() << std::endl;

    ConfigVar<std::vector<int>> cfg_vec_int("vec int",std::vector<int>{1,2,3},"test vec int");
    std::cout << cfg_vec_int.toString() << std::endl;
    cfg_vec_int.fromString("- 4\n- 5\n- 6");
    std::cout << cfg_vec_int.getValue() << std::endl;
    return 0;
}