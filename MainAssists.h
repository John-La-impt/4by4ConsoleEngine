#pragma once
#ifndef MAINASSISTS_H
#define MAINASSISTS_H

#pragma comment(lib, "User32.lib")

#include <iostream>
#include <string>
#include <Windows.h>
#include <thread>
#include <vector>

void getCurrentInputs(bool* inputArray);
int rotateIndex(int px, int py, int* r);
bool doesPieceFit(int nRotation, int nPosX, int nPosY, int pFieldWidth, int pFieldHeight, std::wstring* pPlayer, unsigned char** pField, bool collisionMask[10]);


#endif