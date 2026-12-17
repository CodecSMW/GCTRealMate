#ifndef GCTRM_CMP_H
#define GCTRM_CMP_H

#include <iostream>
#include <fstream>
#include <queue>
#include <stack>
#include <vector>
#include <string>
#include "Code.h"
#include "utility.h"
#include "_cmdArgs.h"
#include "aliasGroup.h"

using namespace std;
extern ofstream logFile, codeset;

#define ISIT(stringCheck) isString(line,stringCheck,tempOff)
#define ISIT2(stringCheck) isString(line,stringCheck)
#define MAXSTRM numeric_limits<streamsize>::max()
#define IGNORE(character) ignore(MAXSTRM,character)
#define STOI_ unsignedConvert(line.substr(tempOff, line.find_first_of(",@") - tempOff), geckoOps.back())
#define _STOI(line1) stoul(line1,nullptr,0)

class compileGCT
{
	struct label { string labelType; int opOffset; };	
	union streamAmbig { ifstream* fileStream; stringstream* macroStream; };
	struct streamPack { streamAmbig* streamUnk; bool isMacro; std::filesystem::path filepath; };
	enum PSAtype {  IC_Basic = 0x00000000, IC_Bit = 0x01000000, IC_Float = 0x02000000, 
					LA_Basic = 0x10000000, LA_Bit = 0x11000000, LA_Float = 0x12000000,
					RA_Basic = 0x20000000, RA_Bit = 0x21000000, RA_Float = 0x22000000};
	enum textMode { seekEnabledCode, geckoCodeMode, opCodeMode, codeMode, finishOpCodeMode };
	enum hookMode { notHooked, hookCode, hookHook, hookPulse, hookPSA };
	ifstream GCTtext;
	ofstream GCTgct;
	string gctName, gctTemp;
	PPCop tempOp;
	queue<Code> geckoOps;
	uint8_t tempVal[4];
	uint8_t header[8] = { 0x00, 0xD0, 0xC0, 0xDE, 0x00, 0xD0, 0xC0, 0xDE };
	uint8_t footer[8] = { 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	int textSize, functionCount, GCTbytes;
	bool breakLine, error;
	uint8_t charPair2Hex(string& line);
	
	int32_t signedConvert(const std::string& str, const Code& codeIn, uint32_t numericalBase = 0);
	uint32_t unsignedConvert(const std::string& str, const Code& codeIn, uint32_t numericalBase = 0);
	uint32_t addressConvert(const std::string& str, const Code& codeIn);
	bool handleAddressSet(string& line, Code& alias);
	void handleRaw(string& line, queue<uint8_t>& content);
	void dumpRawBytes(queue<uint8_t>& content);
	int getArraySize(string& line, int& tempOff);
	int seekLabelDistance(string labelName, int offsetOp, int maxSize, vector<label>& labels);
	bool isJustHex(const string& line, bool enforceLength = 1);
	bool isCodeName(const string& line);
	bool hasAddress(const string& line);
	bool hasType(string& line);
	bool isString(string& line, string comp, int& offset);
	bool isString(string& line, string comp);
	bool isOp(string& line);
	int convCharToHex(char hexchar);
	void processLines(std::filesystem::path name, queue<Code>& geckoOps, bool& error);
	void parseLine(string& temp, string& tempLine, textMode& mode, istream* currentStream,
		vector<label>& labels, queue<uint8_t>& rawBytes, queue<PPCop>& operations);
	void compileAlias(string line, Code& alias, bool isLocal);
	void compileMacro(string line, aliasGroup& replaceList, ifstream* currentStream);
	void openMacro(string& line, Code& macroContain, stringstream*& currentStream);
public:
	std::stack<streamPack> streams;

	compileGCT();
	void compile(const std::filesystem::path& name);
};

#endif