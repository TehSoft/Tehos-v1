#ifndef TERMINAL
#define TERMINAL

#include <tehmain>
#include <tehio>
#include <tehappman.hh>
//#include <tehlang.hh>

namespace teh::tshell{
    void run();
    void esc(uint8 pos = 0);
}

// ezek a parancsok
struct command {
    const char* call;
    void (*func)(char* parancs);
    const char* help;
};
void system(char* parancs);
namespace teh::console {
    void cmd(char* parancs);
    void help(char* parancs);
    void testchars(char* parancs);
    void openapp(char* parancs);
    void echo(char* parancs);
    void cls(char* parancs);
    //void tehlang(char* parancs);
    void exit(char* parancs);
}
#endif //TERMINAL