#include "Menu.hpp"
#include "MainMenu.hpp" // (MainMenu 헤더 추가)
#include <iostream> // (iostream 추가)

using namespace std;

int main() {
    Menu* menu = new Menu(); // (동적 할당으로 수정)

    // (REQ 1.11: 파일에서 시스템 초기화)
    MainMenu main_menu(menu);
    if (!main_menu.initFromFile("sample_initial_condition.txt")) {
        cout << "Failed to initialize system from file. Terminating." << endl;
        delete menu;
        return 1;
    }

    main_menu.init(); // (MainMenu::init() 호출)

    delete menu; // (메모리 해제)
    return 0;
}