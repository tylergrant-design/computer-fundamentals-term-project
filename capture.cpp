#include <filesystem>
#include "capture.h"
using namespace std;

bool capture(string path) {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    // TODO: open camera, preview, save on SPACE, cancel on ESC
    return false;
}

bool compile_DalCard(string* first, string* last, string* banner, string path) {
    // TODO: read image, extract first, last, banner
    return false;
}