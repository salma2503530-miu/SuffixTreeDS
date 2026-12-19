#include "GUI.h"
using namespace std;
int main() {
    Fl_Window* window = createWindow();
    window->show();
    return Fl::run();
}