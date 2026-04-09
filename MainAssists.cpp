//#pragma comment(lib, "User32.lib")

#include "MainAssists.h"

//#include <Windows.h>
//#include <iostream>
//#include <string>

/// the variables ////////////////////////////
//int nScreenWidth = 208; // console screen size x (columns)
//int nScreenHeight = 37; // console screen size y (rows)
//
//std::wstring pFieldChar = L" ABCDEFG=#";
//int pFieldWidth; // playfield
//int pFieldHeight;
//unsigned char* pField = nullptr;
//
//bool inputArray[6];
//
//std::wstring pPlayer;
//wchar_t pPlayerChar;
//int pCurrentX;
//int pCurrentY;
//
//int pScore;

/// added: separate input function --------------------------------------------
// returns what key is pressed
// only uses 6 keys (4 directions + 2 actions)
void getCurrentInputs(bool* inputArray) {
    // 0 - 3 = directions, left - right - up - down
    // 4, 5 = actions 1 and 2
    inputArray[0] = (GetAsyncKeyState(VK_LEFT) & 0x8000) ? true : false;
    inputArray[1] = (GetAsyncKeyState(VK_RIGHT) & 0x8000) ? true : false;
    inputArray[2] = (GetAsyncKeyState(VK_UP) & 0x8000) ? true : false;
    inputArray[3] = (GetAsyncKeyState(VK_DOWN) & 0x8000) ? true : false;
    inputArray[4] = (GetAsyncKeyState((unsigned short)'Z') & 0x8000) ? true : false;
    inputArray[5] = (GetAsyncKeyState((unsigned short)'X') & 0x8000) ? true : false;
}
/// ------------------------------------------------------------------------


int rotateIndex(int px, int py, int* r) {
    if (*r < 0) {
        *r = 3;
    }
    else if (*r > 3) {
        *r = 0;
    }
    switch (*r) {
        case 0: return py * 4 + px; // 0 degrees
        case 1: return 12 + py - (px * 4); // 90 degrees
        case 2: return 15 - (py * 4) - px; // 180 degrees
        case 3: return 3 - py + (px * 4); // 270 degrees
    }
    return 0;
}


/// added: collision checking -----------------------------------------------
bool doesPieceFit(int nRotation, int nPosX, int nPosY, int pFieldWidth, int pFieldHeight, std::wstring* pPlayer, unsigned char** pField, bool collisionMask[10]) {
    // loop through the piece grid
    for (int py = 0; py < 4; py++)
        for (int px = 0; px < 4; px++) {
            // get index into piece
            int _rotate = nRotation;
            int pi = rotateIndex(px, py, &_rotate);

            // get index into field
            int fi = (nPosY + py) * pFieldWidth + (nPosX + px); // remember the play field is represented in code as a 1d array
            //std::cout << "printing fi " << fi << " getting: " << (*pField)[fi] << std::endl;

            if (nPosX + px >= 0 && nPosX + px < pFieldWidth) {
                if (nPosY + py >= 0 && nPosY + py < pFieldHeight) {
                    for (int i = 0; i < 10; i++) {
                        if (collisionMask[i]) {
                            if ((*pPlayer)[pi] == L'X' && ((*pField)[fi] == i)) { // should be != 0 -- figure smthg out
                                return false; // fail
                            }
                        }
                    }
                }
            }
        }
    return true;
}
/// ---------------------------------------------------------------------------------------------------
/*
    field value 0 means nothing 
    for tetris game we want collision with everything
    for flower game we want collision with 9 only
*/