#include <iostream>
extern "C" const char* hypergrid_version_c(void);
int main(){ std::cout << "HyperGrid-AI version: " << hypergrid_version_c() << "\n"; }
