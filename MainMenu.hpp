// MainMenu.hpp
#pragma once
#include "Menu.hpp"
#include <string>   // 추가
#include <vector>   // 추가
#include <fstream>  // 추가

using namespace std;

class MainMenu : public Menu {
public:
    MainMenu(Menu* menu); // (기존 생성자 유지 - 포인터로 받는다고 가정)
    ~MainMenu(); //소멸자 선언

    // ▼ [추가] 파일 초기화 함수 선언
    bool initFromFile(const string& filename);

    // ... 기존 createATM, createBank 등은 삭제 ...
    void init(); // (매개변수 없이 호출하도록 수정 권장, 혹은 기존 유지)
};