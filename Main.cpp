#include "GameLogic.h"
// *** import a new logic here ***
#include "SampleLogic1.h"

using namespace std; ////////////////////////////////////////////////////// -------------------------------------------------------------------------------

/// the variables ////////////////////////////
int nScreenWidth = 208; // console screen size x (columns)
int nScreenHeight = 37; // console screen size y (rows)

wstring pFieldChar = L" ABCDEFG=#";
int pFieldWidth; // playfield
int pFieldHeight;
unsigned char* pField = nullptr;

bool inputArray[6];

wstring pPlayer;
wchar_t pPlayerChar;
int pCurrentX;
int pCurrentY;
int pScore;

int main() {
    cout << "Hello World !" << endl;

    /// init the console ---------------------------------------------------------------------------
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int consoleColumns, consoleRows;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    consoleColumns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    consoleRows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    nScreenHeight = consoleRows;
    nScreenWidth = consoleColumns;
    // screen buffer
    wchar_t* screen = new wchar_t[nScreenWidth * nScreenHeight];
    for (int i = 0; i < nScreenWidth * nScreenHeight; i++) screen[i] = L' ';
    HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    SetConsoleActiveScreenBuffer(hConsole);
    DWORD dwBytesWritten = 0;
    /// -----------------------------------------------------------------------------------------------

    /// ************************ init (additional) game functionalities *******************************************************************************************************
    GameLogic* gameLogic = new GameLogic(&pField, &pFieldHeight, &pFieldWidth, &pPlayer, &pPlayerChar, &pCurrentX, &pCurrentY, &pScore, inputArray);
    /// ***********************************************************************************************************************************************************

    /// game loop -----------------------------------------------------------------------------------
    bool bGameOver = false;
    while (!bGameOver) {

        /// ********************************* run the (additional) game logic ***************************************************************************************************
        (*gameLogic).gameLogic(&bGameOver);
        //(*sampleLogic1).gameLogic(&bGameOver);
        /// ********************************************************************************************************************************************************

        // render output loop -- try to keep this the same --------------------------------------------------------------------
        // draw field
        for (int x = 0; x < pFieldWidth; x++)
            for (int y = 0; y < pFieldHeight; y++)
                screen[(y + 2) * nScreenWidth + (x + 2)] = pFieldChar[pField[y * pFieldWidth + x]];

        // draw character object
        int indexProgress = 0;
        for (int py = 0; py < 4; py++) {
            for (int px = 0; px < 4; px++) {
                if (pPlayer[indexProgress] != L'.') {
                    //screen[(pCurrentY + py + 2) * nScreenWidth + (pCurrentX + px + 2)] = L'U';
                    screen[(pCurrentY + py + 2) * nScreenWidth + (pCurrentX + px + 2)] = pPlayerChar;
                }
                indexProgress++;
            }
        }

        // draw score
        swprintf_s(&screen[2 * nScreenWidth + pFieldWidth + 6], 16, L"SCORE: %8d", pScore);

        // display frame
        WriteConsoleOutputCharacterW(hConsole, screen, nScreenWidth * nScreenHeight, { 0, 0 }, &dwBytesWritten);
        // end of render output ---------------------------------------------------------------------------------------------------------------
    }
    /// --------------------------------------------------------------------------------------------------------------------------

    // done

    std::cout << "Game Over!! Score:" << pScore << endl;
    system("pause");
    delete(pField);
    delete(screen);
    return EXIT_SUCCESS;
}