#include "libs/main"
#include <tehsound.hh>

namespace teh::apps::test {
    bool run(char* args) {
        teh::clear();
        teh::print(startpage, {teh::color::brown, teh::color::current});
        teh::print(emptyline, {teh::color::brown, teh::color::current});
        teh::print(endpage, {teh::color::brown, teh::color::current});
        teh::set_cursor(38, 1);
        teh::cout << "TEST";
        teh::set_cursor(0, 3);
        teh::cout << "Ez egy tesztapp.\n";
        /*teh::cout << "Ismerd meg a zenet!";
        teh::set_cursor(0, 24);
        teh::char_fill('=', {teh::color::brown, teh::color::current});
        for (auto& i : play) {
            teh::playsound(i);
        }*/
        return true;
    }
}
namespace teh::apps::otherapp {
    bool run(char* args) {
        teh::print("Vegzetes hiba!\nAllitsa le a gepet!", {teh::color::red, teh::color::current});
        wait(1000);
        teh::clear();
        while (true) {
            wait(10);
            teh::playsound(1000, 10);
            teh::playsound(250, 10);
            teh::playsound(1500, 10);
            teh::playsound(2000, 10);
            teh::clear(teh::color::red);
            wait(10);
            teh::playsound(1000, 10);
            teh::playsound(250, 10);
            teh::playsound(1500, 10);
            teh::playsound(2000, 10);
            teh::clear(teh::color::black);
        }
    }
}