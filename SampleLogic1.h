#pragma once
#ifndef SAMPLELOGIC1_H
#define SAMPLELOGIC1_H

#include "GameLogic.h"

class SampleLogic1 : public GameLogic {
	public:
		SampleLogic1();
		SampleLogic1(unsigned char** pFieldPtr, int* pFieldHeight, int* pFieldWidth, std::wstring* pPlayer, wchar_t* pPlayerChar, int* pCurrentX, int* pCurrentY, int* pScore, bool* inputArray);

		void gameInit() override;
		void gameLogic(bool* gameOverFlag) override;

	private:
		std::wstring flower;
		std::wstring walk[2];
		bool collisionMask[10] = { false, false, false, false, false, false, false, false, false, true };
		int walkFrame = 0;
		bool touchFlower(int nRotation, int nPosX, int nPosY, int pFieldWidth, int pFieldHeight, std::wstring* pPlayer, unsigned char** pField);
};

#endif
