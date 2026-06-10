#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <fstream>
#include <string>
#include <stdint.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <vector>
#include <thread>
/*
void guiThr(float angles[32][2], float *cameraXAngle, float *cameraYAngle) {
	HDC gameHdc = GetDC(FindWindowA(NULL, "Fistful of Frags"));
	int i = 0;
	RECT debugBox = { 0,0,300,200 };
	RECT enemyBox = { 0, 0, 0, 0 };
	while (true) {
		if (angles[i][0] != 0)
		{
			SetTextColor(gameHdc, RGB(0, 0, 255));
			float cameraXDiff = *cameraXAngle - angles[i][0];
			float cameraYDiff = angles[i][1] - *cameraYAngle + 7;
			int xratio = (cameraXDiff * 1176)/120.0 + ((float)1176/2);
			int yratio = (cameraYDiff * 664) / 80.0 + ((float)664 / 2);
			char charxratio[1024];
			sprintf_s(charxratio, "error drawing pixel\nxViewAngle Diff: %f\n yViewAngle Diff: %f", cameraXDiff, cameraYDiff);
			enemyBox.left = xratio - 50;
			enemyBox.right = xratio + 50;
			enemyBox.top = yratio - 50;
			enemyBox.bottom = yratio + 50;
			int res = DrawTextA(gameHdc, "enemy", 6, &enemyBox, DT_CENTER);
			if (res == 0) {
				SetTextColor(gameHdc, RGB(255, 0, 0));
				DrawTextA(gameHdc, charxratio , 1024, &debugBox, DT_LEFT);
			}
			else {
				SetTextColor(gameHdc, RGB(0, 255, 0));
				sprintf_s(charxratio, "xViewAngle Diff: %f\n yViewAngle Diff: %f", cameraXDiff, cameraYDiff);
				DrawTextA(gameHdc, charxratio, 1024, &debugBox, DT_LEFT);
			}
		}
		if (i > 32)
		{
			i = 0;
		}
		else {
			i++;
		}
		
	}
}

*/

void* getModuleBaseAddress(char moduleName[], int proc, bool gameBaseAdd = FALSE) {
	HANDLE moduleSnap = CreateToolhelp32Snapshot((TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32), proc);
	MODULEENTRY32 modEnt;
	modEnt.dwSize = sizeof(MODULEENTRY32);
	bool res = Module32First(moduleSnap, &modEnt);
	if (gameBaseAdd)
	{
		return modEnt.modBaseAddr;
	}
	if (res == TRUE)
	{
		std::cout << "copied buffer\n";
	}
	else {
		std::cout << "couldnt copy module to buffer\n";
		exit(-1);
	}
	bool found = false;
	while (!found)
	{
		modEnt.dwSize = sizeof(MODULEENTRY32);
		if (Module32Next(moduleSnap, &modEnt) == false) {
			break;
		}
		for (int i = 0; i < 11; i++) {
			if (static_cast<char>(modEnt.szModule[i]) == moduleName[i])
			{

			}
			else {
				break;
			}
			if (i == 10)
			{
				found = true;
			}
		}

	}
	if (found)
	{
		std::cout << "module found\n";
		return modEnt.modBaseAddr;
	}
	else {
		std::cout << "couldnt find module\n";
	}
}

void* getAddressByPointer(HANDLE gameProc, LPVOID gameBaseAddress, int* offsets, int size) {
	void* pointer = gameBaseAddress;
	for (int i = 0; i < size; i++)
	{
		if (i != size - 1)
		{
			bool exists = ReadProcessMemory(gameProc, (LPCVOID)((uintptr_t)pointer + offsets[i]), &pointer, 4, NULL);
			if (!exists)
			{
				return 0;
			}
		}
		else {
			return (void*)((uintptr_t)pointer + offsets[i]);
		}
	}
	return pointer;
}

int get4ByteValue(HANDLE gameProc, void* address) {
	int res;
	bool exists = ReadProcessMemory(gameProc, address, &res, 4, NULL);
	if (!exists) {
		return -1;
	}
	return res;
}

float getFloatValue(HANDLE gameProc, void* address) {
	float res;
	bool exists = ReadProcessMemory(gameProc, address, &res, 4, NULL);
	if (!exists) {
		return -1;
	}
	return res;
}

int main(){
	HANDLE idk = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	PROCESSENTRY32 ent1;
	ent1.dwSize = sizeof(PROCESSENTRY32);
	char stringToCheck[] = "hl2.exe";
	int gameId = 0;
	bool a = Process32First(idk, &ent1);
	bool check = Process32Next(idk, &ent1);
	int p = 0;
	while (check)
	{
		for (int i = 0; i < sizeof(ent1.szExeFile); i++)
		{
			if (static_cast<char>(ent1.szExeFile[i]) == stringToCheck[p])
			{
				if (p == sizeof(stringToCheck) - 1)
				{

					gameId = ent1.th32ProcessID;
				}
				p++;
			}
			else if (p != 0) {
				p = 0;
			}
		}
		check = Process32Next(idk, &ent1);
	}

	if (gameId != 0)
	{
		std::cout << "game id: " << gameId << "\n";
	}
	else {
		std::cout << "game process not found";
		exit(-1);
	}
	HANDLE gameProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, gameId);
	if (gameProc == NULL) {
		std::cout << "not able to open game process";
		exit(-1);
	}
	char moduleName[] = "client.dll";
	void* entityListAddress = getModuleBaseAddress(moduleName, gameId, false);
	char moduleName1[] = "engine.dll";
	void* engineAddress = getModuleBaseAddress(moduleName1, gameId, false);
	
	int xviewPos[] = { 0x47C340 };
	int yviewPos[] = { 0x47C33C };
	int pabsYpos[] = { 0x0059965C , 0x280 };
	int pabsXpos[] = { 0x0059965C , 0x284 };
	int posAddresses[9][3] = {
		{ 0x0059965C , 0x580 , 0x12C },
		{ 0x0059965C , 0x580 , 0x13C },
		{ 0x0059965C , 0x580 , 0x14C },
		{ 0x0059965C, 0x38 },
		{ 0x0059965C, 0x2C },
		{ 0x0059965C, 0xB8 },
		{ 0x0059965C, 0xE0 },
		{ 0x0059965C, 0xB6 },
		{ 0x0059965C, 0x184 }
	};
	struct entity {
		public:
			int enemyNum;
			int health;
			float xpos;
			float ypos;
			float zpos;
			float viewx;
			float viewy;
			int alive;
			int height;
			int team;
			int player;
			float afterDeathxpos = -1;
			int rendered;
	};
	float positions[32][2] = {0};
	float cameraXAngle = 0;
	float cameraYAngle = 0;
	entity p1;
	//std::thread t1(&guiThr, positions, &cameraXAngle, &cameraYAngle);
	while (true) {
		std::vector<entity*>* enemies = new std::vector<entity*>;
		bool playerFound = false;
		int offset = 0x00;
		int i = 0;
		 do{
			enemies->push_back(new entity);
			enemies->at(i)->enemyNum = i + 1;
			int toLoad[3] = {posAddresses[0][0] + offset, posAddresses[0][1], posAddresses[0][2]};
			enemies->at(i)->ypos = getFloatValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 3));
			toLoad[0] = posAddresses[1][0] + offset;
			toLoad[1] = posAddresses[1][1];
			toLoad[2] = posAddresses[1][2];
			enemies->at(i)->xpos = getFloatValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 3));
			toLoad[0] = posAddresses[2][0] + offset;
			toLoad[1] = posAddresses[2][1];
			toLoad[2] = posAddresses[2][2];
			enemies->at(i)->zpos = getFloatValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 3));
			toLoad[0] = posAddresses[3][0] + offset;
			toLoad[1] = posAddresses[3][1];
			enemies->at(i)->health = get4ByteValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
			toLoad[0] = posAddresses[5][0] + offset;
			toLoad[1] = posAddresses[5][1];
			enemies->at(i)->team = get4ByteValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
			toLoad[0] = posAddresses[6][0] + offset;
			toLoad[1] = posAddresses[6][1];
			enemies->at(i)->player = get4ByteValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
			if (enemies->at(i)->player == 1)
			{
				p1 = *enemies->at(i);
				playerFound = true;
				toLoad[0] = pabsYpos[0] + offset;
				toLoad[1] = pabsYpos[1];
				p1.ypos = getFloatValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
				toLoad[0] = pabsXpos[0] + offset;
				toLoad[1] = pabsXpos[1];
				p1.xpos = getFloatValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
				p1.viewx = getFloatValue(gameProc, getAddressByPointer(gameProc, engineAddress, xviewPos, 1));
				p1.viewy = getFloatValue(gameProc, getAddressByPointer(gameProc, engineAddress, yviewPos, 1));
			}
			toLoad[0] = posAddresses[7][0] + offset;
			toLoad[1] = posAddresses[7][1];
			enemies->at(i)->alive = get4ByteValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
			toLoad[0] = posAddresses[8][0] + offset;
			toLoad[1] = posAddresses[8][1];
			enemies->at(i)->rendered = get4ByteValue(gameProc, getAddressByPointer(gameProc, entityListAddress, toLoad, 2));
			if (enemies->at(i)->alive == 3) {
				enemies->at(i)->afterDeathxpos = enemies->at(i)->xpos;
			}
			offset = offset + 0x10;
			i++;
		}while (i < 4);
		 if (playerFound)
		 {
			 entity closestEnemy;
			 float distance = 100000;
			 float xDist;
			 float yDist;
			 float zDist;
			 bool enemyFound = false;
			 for (int i = 0; i < enemies->size(); i++)
			 {
				 xDist = p1.xpos - enemies->at(i)->xpos;
				 yDist = p1.ypos - enemies->at(i)->ypos;
				 if (enemies->at(i)->player != 1 && enemies->at(i)->alive == 0 && enemies->at(i)->xpos != -1 && enemies->at(i)->afterDeathxpos != enemies->at(i)->xpos && enemies->at(i)->rendered == 0) {
					 std::cout << "Entrato nel Loop YAYYYY" << std::endl;
					 float xViewAngle = 0;
					 float distanceZ = 0;
					 float yViewAngle = 0;
					 distance = sqrt((xDist * xDist) + (yDist * yDist));
					 closestEnemy = *enemies->at(i);
					 closestEnemy.zpos = closestEnemy.zpos - 2;
					 xDist = p1.xpos - closestEnemy.xpos;
					 yDist = p1.ypos - closestEnemy.ypos;
					 zDist = p1.zpos - closestEnemy.zpos;
					 xViewAngle = asin(xDist / distance) * (180 / M_PI);
					 distanceZ = sqrt((distance * distance) + (zDist * zDist));
					 yViewAngle = asin(distance / distanceZ) * (180 / M_PI);
					 xViewAngle = -xViewAngle;
					 yViewAngle = yViewAngle - 90;
					 if (p1.zpos > closestEnemy.zpos)
					 {
						 yViewAngle = -yViewAngle;
					 }
					 if (p1.ypos > closestEnemy.ypos && p1.xpos > closestEnemy.xpos)
					 {
						 xViewAngle = -90 + (-90 - xViewAngle);
					 }
					 else if (p1.ypos > closestEnemy.ypos && p1.xpos < closestEnemy.xpos) {
						 xViewAngle = 90 + (90 - xViewAngle);
					 }
					 if (GetKeyState(VK_RBUTTON) & 0x8000)
					 {
						WriteProcessMemory(gameProc, getAddressByPointer(gameProc, engineAddress, yviewPos, 1), &yViewAngle, sizeof(yViewAngle), NULL);
						WriteProcessMemory(gameProc, getAddressByPointer(gameProc, engineAddress, xviewPos, 1), &xViewAngle, sizeof(xViewAngle), NULL);
					 }
					 positions[i][0] = xViewAngle;
					 positions[i][1] = yViewAngle;
					 cameraXAngle = getFloatValue(gameProc, getAddressByPointer(gameProc, engineAddress, xviewPos, 1));
					 cameraYAngle = getFloatValue(gameProc, getAddressByPointer(gameProc, engineAddress, yviewPos, 1));
					 delete enemies;
				 }
			 }
		 }
	}
	return 0;
}