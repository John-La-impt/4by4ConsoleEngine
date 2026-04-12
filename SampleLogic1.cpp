#include "SampleLogic1.h"

SampleLogic1::SampleLogic1() {}

SampleLogic1::SampleLogic1(unsigned char** pFieldPtr, int* pFieldHeight, int* pFieldWidth, std::wstring* pPlayer, wchar_t* pPlayerChar, int* pCurrentX, int* pCurrentY, int* pScore, bool* inputArray) {
    this->pFieldHeight = pFieldHeight;
    this->pFieldWidth = pFieldWidth;
    this->pPlayer = pPlayer;
    this->pPlayerChar = pPlayerChar;
    this->pCurrentX = pCurrentX;
    this->pCurrentY = pCurrentY;
    this->pField = pFieldPtr;
    this->pScore = pScore;
    this->inputArray = inputArray;
    gameInit();
}

void SampleLogic1::gameInit() {
    // create play field ---------------------------------------------------------------------------------
    *pFieldWidth = 80;
    *pFieldHeight = 20;
    *pField = new unsigned char[(*pFieldWidth) * (*pFieldHeight)]; // Create play field buffer
    //(*pField) = (unsigned char*) malloc((*pFieldWidth) * (*pFieldHeight) * sizeof(unsigned char));
    std::cout << *pFieldWidth << ' ' << *pFieldHeight << std::endl;
    for (int y = 0; y < *pFieldHeight; y++) // Board Boundary
        for (int x = 0; x < *pFieldWidth; x++)
            (*pField)[y * (*pFieldWidth) + x] = (x == 0 || y == 0 || x == (*pFieldWidth) - 1 || y == (*pFieldHeight) - 1) ? 9 : 0;
    // -----------------------------------------------------------------------------------------------

    // create assets ----------------------------------------------------------------------------------
    walk[0].append(L"..X.");
    walk[0].append(L".X..");
    walk[0].append(L"X.X.");
    walk[0].append(L"X.X.");

    walk[1].append(L"..X.");
    walk[1].append(L"..X.");
    walk[1].append(L".XX.");
    walk[1].append(L"XX..");

    flower.append(L"....");
    flower.append(L".XX.");
    flower.append(L".XX.");
    flower.append(L"....");

    // put the flower somewhere
    //int fieldFlowerStart = 1 * (*pFieldWidth) + 1;
    int flowerIndex = 0;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (flower[flowerIndex] == L'X') {
                (*pField)[(1 + y) * (*pFieldWidth) + (1 + x)] = 7;
                
            }
            flowerIndex++;
        }
    }

    *pCurrentX = *pFieldWidth / 2;
    *pCurrentY = *pFieldHeight / 2;
    *pPlayer = walk[0];
    
}

bool SampleLogic1::touchFlower(int nRotation, int nPosX, int nPosY, int pFieldWidth, int pFieldHeight, std::wstring* pPlayer, unsigned char** pField) {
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
                    if ((*pPlayer)[pi] == L'X' && ((*pField)[fi] == 7)) {
                        // remove the flower
                        // check topleft, top, topright, left, right, botleft, bot, botright
                        // so start top left
                        int yHit = (nPosY + py) - 1;
                        int xHit = (nPosX + px) - 1;
                        int xCurrent = 0;
                        int yCurrent = 0;
                        //int fHit = yHit * pFieldWidth + xHit;
                        (*pField)[fi] = 0;
                        for (int yH = 0; yH < 3; yH++) {
                            for (int xH = 0; xH < 3; xH++) {
                                yCurrent = yHit + yH;
                                xCurrent = xHit + xH;
                                (*pField)[yCurrent * pFieldWidth + xCurrent] = 0;
                            }
                        }
                        return true; // about to touch flower
                    }
                }
            }
        }
    return false;
}

void SampleLogic1::gameLogic(bool* gameOverFlag) {
    // game timing
    std::this_thread::sleep_for(std::chrono::milliseconds(50)); // game tick

    // inputs handling
    getCurrentInputs(inputArray);
    bool walked = false;
    if (inputArray[0] && doesPieceFit(pCurrentRotation, *pCurrentX - 1, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentX = *pCurrentX - 1;
        walked = true;
        if (touchFlower(pCurrentRotation, *pCurrentX - 1, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField)) {
            *pScore += 25;
        }
    }
    if (inputArray[1] && doesPieceFit(pCurrentRotation, *pCurrentX + 1, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentX = *pCurrentX + 1;
        walked = true;
        if (touchFlower(pCurrentRotation, *pCurrentX + 1, *pCurrentY, *pFieldWidth, *pFieldHeight, pPlayer, pField)) {
            *pScore += 25;
        }
    }
    if (inputArray[2] && doesPieceFit(pCurrentRotation, *pCurrentX, *pCurrentY - 1, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentY = *pCurrentY - 1;
        walked = true;
        if (touchFlower(pCurrentRotation, *pCurrentX, *pCurrentY - 1, *pFieldWidth, *pFieldHeight, pPlayer, pField)) {
            *pScore += 25;
        }
    }
    if (inputArray[3] && doesPieceFit(pCurrentRotation, *pCurrentX, *pCurrentY + 1, *pFieldWidth, *pFieldHeight, pPlayer, pField, collisionMask)) {
        *pCurrentY = *pCurrentY + 1;
        walked = true;
        if (touchFlower(pCurrentRotation, *pCurrentX, *pCurrentY + 1, *pFieldWidth, *pFieldHeight, pPlayer, pField)) {
            *pScore += 25;
        }
    }

    
    walkFrame = (walked && walkFrame == 0) ? 1 : 0;
    (*pPlayer) = walk[walkFrame];

    if (inputArray[4]) {
        *gameOverFlag = true;
    }
}