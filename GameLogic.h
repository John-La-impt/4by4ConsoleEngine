#pragma once
#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <iostream>
#include <string>
#include <vector>
#include <thread>

#include "MainAssists.h"

class GameLogic {
    public:
        GameLogic();
        GameLogic(unsigned char** pFieldPtr, int* pFieldHeight, int* pFieldWidth, std::wstring* pPlayer, wchar_t* pPlayerChar, int* pCurrentX, int* pCurrentY, int* pScore, bool* inputArray);

        /// variables 1 required from main, these should stay same -------------------------------------------------------------------------------
        int* pFieldHeight;
        int* pFieldWidth;
        std::wstring* pPlayer;
        wchar_t* pPlayerChar;
        int* pCurrentX;
        int* pCurrentY;
        unsigned char** pField;
        int* pScore;
        bool* inputArray;
        /// for the GameLogic
        bool initted = false;
        // these functions should be changed in the child class
        virtual void gameInit();
        virtual void gameLogic(bool* gameOverFlag);
        int pCurrentRotation = 0;
        /// ---------------------------------------------------------------------------------------------------------------------------------------------------

    private: // private so none of the things below will be gotten by child class
        /// variables 2 to be init before game runs, these should be changed, as these are not inherited  ----------------------------------------------------------
        int nCurrentPiece = 0;
        bool bRotateHoldL = false;
        bool bRotateHoldR = false;
        int nSpeed = 20;
        int nSpeedCounter = 0;
        bool bForceDown = false;
        int nPieceCount = 0;
        int nScore = 0;
        std::vector<int> vLines;
        std::wstring tetromino[7];
        bool collisionMask[10] = { false, true, true, true, true, true, true, true, true, true };
        std::wstring pPlayerChars = L"UZSTJLO";
        /// addditional functions should be changed, as these are not inherited -------------------------------------------------------------------
        void rotateObj(std::wstring& objGrid, int* rotateDeg);
        /// ------------------------------------------------------------------------------------------------------------------------------------------
};

#endif