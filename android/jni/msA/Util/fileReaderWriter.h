#pragma once

#include <string>


bool beginSave(std::string fileName, int headerChunk);

void endSave();

bool beginLoad(std::string fileName, int headerChunk);

void endLoad();

void saveChar(unsigned char val);

void saveInt(int val);

void saveFloat(float val);

void saveString(std::string val);

unsigned char loadChar();

int loadInt();

float loadFloat();

std::string loadString();

void deleteFile(std::string fileName);

//void createDir(std::string dirName);

std::string getFileName(const char* fileName);

