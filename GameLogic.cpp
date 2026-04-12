#include "GameLogic.h"

GameLogic::GameLogic() {}

GameLogic::GameLogic(unsigned char** pFieldPtr, int* pFieldHeight, int* pFieldWidth, std::wstring* pPlayer, wchar_t* pPlayerChar, int* pCurrentX, int* pCurrentY, int* pScore, bool* inputArray) {
    this->pFieldHeight = pFieldHeight;
    this->pFieldWidth = pFieldWidth;
    this->pPlayer = pPlayer;
    this->pPlayerChar = pPlayerChar;
    this->pCurrentX = pCurrentX;
    this->pCurrentY = pCurrentY;
    this->pField = pFieldPtr;
    this->inputArray = inputArray;
    this->pScore = pScore;
    gameInit();
}


void GameLogic::gameInit() {
    // Create assets before game runs ----------------------------------------------------------------------------------
    
    // create play field ---------------------------------------------------------------------------------
    *pFieldWidth = 12;
    *pFieldHeight = 18;
    *pField = new unsigned char[(*pFieldWidth) * (*pFieldHeight)]; // Create play field buffer
    //(*pField) = (unsigned char*) malloc((*pFieldWidth) * (*pFieldHeight) * sizeof(unsigned char));
    std::cout << *pFieldWidth << ' ' << *pFieldHeight << std::endl;
    for (int y = 0; y < *pFieldHeight; y++) // Board Boundary
        for (int x = 0; x < *pFieldWidth; x++)
            (*pField)[y * (*pFieldWidth) + x] = (x == 0 || x == (*pFieldWidth) - 1 || y == (*pFieldHeight) - 1) ? 9 : 0;
    // -----------------------------------------------------------------------------------------------

    // create tetrominoes ------------------------------------------------------------------------------------------------
    tetromino[0].append(L"..X.");
    tetromino[0].append(L"..X.");
    tetromino[0].append(L"..X.");
    tetromino[0].append(L"..X.");

    tetromino[1].append(L"..X.");
    tetromino[1].append(L".XX.");
    tetromino[1].append(L".X..");
    tetromino[1].append(L"....");

    tetromino[2].append(L".X..");
    tetromino[2].append(L".XX.");
    tetromino[2].append(L"..X.");
    tetromino[2].append(L"....");

    tetromino[3].append(L".XXX");
    tetromino[3].append(L"..X.");
    tetromino[3].append(L"....");
    tetromino[3].append(L"....");

    tetromino[4].append(L"..X.");
    tetromino[4].append(L"..X.");
    tetromino[4].append(L".XX.");
    tetromino[4].append(L"....");

    tetromino[5].append(L".X..");
    tetromino[5].append(L".X..");
    tetromino[5].append(L".XX.");
    tetromino[5].append(L"....");

    tetromino[6].append(L".XX.");
    tetromino[6].append(L".XX.");
    tetromino[6].append(L"....");
    tetromino[6].append(L"....");

    *pCurrentX = *pFieldWidth / 2;
    *pCurrentY = 0;
    *pPlayer = tetromino[nCurrentPiece];
    *pPlayerChar = pPlayerChars[nCurrentPiece];
    /// ----------------------------------------------------------------------------------------------------------------------------------
    /*initted = true;*/
}


/// additional functions ----------------------------------------------------------------------------------------------------------
void GameLogic::rotateObj(std::wstring& objGrid, int* rotateDeg) {
    std::wstring copy = objGrid;
    // rotateDeg (all clockwise): 0 = 0 deg, 1 = 90', 2 = 180', 3 = 270'
    if (*rotateDeg < 0) {
        *rotateDeg = 3;
    }
    else if (*rotateDeg > 3) {
        *rotateDeg = 0;
    }
    int index = 0;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            objGrid[index] = copy[rotateIndex(x, y, rotateDeg)]; // 0 degrees
            index++;
        }
    }
    *rotateDeg = 0;
}

// functions
void GameLogic::gameLogic(bool* gameOverFlag) {
    // the entire function will be looped constantly

    // initialize if need to
    /*if (!initted) {
        gameInit();
    }*/
    /// game logic -------------------------------------------------------------------------------------

    // need to remove the completed lines here for now
    if (!vLines.empty()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // delay for a bit
        // now clear the lines
        for (auto& v : vLines) {
            for (int px = 1; px < *pFieldWidth - 1; px++) {
                for (int py = v; py > 0; py--)
                    (*pField)[py * (*pFieldWidth) + px] = (*pField)[(py - 1) * (*pFieldWidth) + px];
                (*pField)[px] = 0;
            }
        }
        vLines.clear();
    }

    // game timing
    std::this_thread::sleep_for(std::chrono::milliseconds(50)); // game tick
    nSpeedCounter++;
    bForceDown = (nSpeedCounter == nSpeed);


    // inputs handling
    getCurrentInputs(inputArray);
    if (inputArray[0] && doesPieceFit(pCurrentRotation, *pCurrentX - 1, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentX = *pCurrentX - 1;
    }
    if (inputArray[1] && doesPieceFit(pCurrentRotation, *pCurrentX + 1, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentX = *pCurrentX + 1;
    }
    if (inputArray[3] && doesPieceFit(pCurrentRotation, *pCurrentX, *pCurrentY + 1, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentY = *pCurrentY + 1;
    }
    if (inputArray[5]) {
        pCurrentRotation += (bRotateHoldR && doesPieceFit(pCurrentRotation + 1, *pCurrentX, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) ? 1 : 0;
        bRotateHoldR = false;
    }
    else {
        bRotateHoldR = true;
    }
    if (inputArray[4]) {
        pCurrentRotation += (bRotateHoldL && doesPieceFit(pCurrentRotation - 1, *pCurrentX, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) ? -1 : 0;
        bRotateHoldL = false;
    }
    else {
        bRotateHoldL = true;
    }

    // rotate the entire piece
    rotateObj(*pPlayer, &pCurrentRotation);

    if (bForceDown) {
        nSpeedCounter = 0;

        if (doesPieceFit(pCurrentRotation, *pCurrentX, *pCurrentY + 1, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask))
            (*pCurrentY)++;
        // if the piece fit then keep moving it down
        else { // if it does not fit
            // lock the current piece in the field
            int indexProgress = 0;
            for (int py = 0; py < 4; py++) {
                for (int px = 0; px < 4; px++) {
                    if ((*pPlayer)[indexProgress] == L'X') {
                        //(*pField)[(*pCurrentY + py) * (*pFieldWidth) + (*pCurrentX + px)] = nCurrentPiece + 1;
                        // set the index of the field to value of piece + 1 -> this matters on line designated **
                        (*pField)[(*pCurrentY + py) * (*pFieldWidth) + (*pCurrentX + px)] = 7;
                    }
                    indexProgress++;
                }
            }

            // speed up the game
            // nPieceCount++;
            // if (nPieceCount % 10 == 0)
            //     if (nSpeed >= 10) nSpeed--;

            // check have we got a completed line
            for (int py = 0; py < 4; py++) {
                if (*pCurrentY + py < *pFieldHeight - 1) {
                    bool bLine = true;
                    for (int px = 1; px < (*pFieldWidth) - 1; px++) {
                        bLine &= ((*pField)[((*pCurrentY) + py) * (*pFieldWidth) + px]) != 0;
                    }

                    if (bLine) {
                        // remove the line, set it to =
                        for (int px = 1; px < (*pFieldWidth) - 1; px++)
                            (*pField)[(*pCurrentY + py) * (*pFieldWidth) + px] = 8;

                        vLines.push_back((*pCurrentY) + py);
                        *pScore += 25;
                    }
                }
            }

            // choose next piece - once the current piece is ONTO the field, the nextPiece is NOT that locked piece anymore
            *pCurrentX = *pFieldWidth / 2;
            *pCurrentY = 0;
            pCurrentRotation = 0;
            nCurrentPiece = rand() % 7;
            *pPlayer = tetromino[nCurrentPiece];
            *pPlayerChar = pPlayerChars[nCurrentPiece];
            //std::cout << "got this: " << *pPlayerChar << std::endl;

            // if does not fit
            *gameOverFlag = !doesPieceFit(pCurrentRotation, *pCurrentX, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask);
        }
    }
    /// end of game logic --------------------------------------------------------------------------------------------------------------
}

