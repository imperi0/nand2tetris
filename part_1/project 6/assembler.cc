#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <bitset>

std::unordered_map<std::string, std::string> destTable={
    	{"", "000"}, 
	{"M", "001"}, 
	{"D", "010"}, 
	{"MD", "011"}, 
	{"A", "100"}, 
	{"AM", "101"}, 
	{"AD", "110"}, 
	{"AMD", "111"}
};

std::unordered_map<std::string, std::string> jumpTable={
    	{"", "000"}, 
	{"JGT", "001"}, 
	{"JEQ", "010"}, 
	{"JGE", "011"}, 
	{"JLT", "100"}, 
	{"JNE", "101"}, 
	{"JLE", "110"}, 
	{"JMP", "111"}
};

std::unordered_map<std::string, std::string> compTable={
	// A=0, uses A
    	{"0", "0101010"}, 
	{"1", "0111111"}, 
	{"-1", "0111010"}, 
	{"D", "0001100"}, 
	{"A", "0110000"}, 
	{"!D", "0001101"}, 
	{"!A", "0110001"}, 
	{"-D", "0001111"}, 
	{"-A", "0110011"}, 
	{"D+1", "0011111"}, 
	{"A+1", "0110111"}, 
	{"D-1", "0001110"}, 
	{"A-1", "0110010"}, 
	{"D+A", "0000010"}, 
	{"D-A", "0010011"}, 
	{"A-D", "0000111"}, 
	{"D&A", "0000000"}, 
	{"D|A", "0010101"}, 
	// A=1, uses M (RAM[A])
	{"M", "1110000"}, 
	{"!M", "1110001"}, 
	{"-M", "1110011"}, 
	{"M+1", "1110111"}, 
	{"M-1", "1110010"}, 
	{"D+M", "1000010"}, 
	{"D-M", "1010011"}, 
	{"M-D", "1000111"}, 
	{"D&M", "1000000"}, 
	{"D|M", "1010101"}
};

std::unordered_map<std::string, int> symbolTable={
	{"R0", 0},
	{"R1", 0},
	{"R2", 0},
	{"R3", 0},
	{"R4", 0},
	{"R5", 0},
	{"R6", 0},
	{"R7", 0},
	{"R8", 0},
	{"R9", 0},
	{"R10", 0},
	{"R11", 0},
	{"R12", 0},
	{"R13", 0},
	{"R14", 0},
	{"R15", 0},
	{"SP", 0}, 
	{"LCL", 1}, 
	{"ARG", 2},
	{"THIS", 3}, 
	{"THAT", 4},
	{"SCREEN", 16384}, 
	{"KBD", 24576}
};

int romAddress=0;
int nextAddress=16;

std::string process(std::string s){
	size_t skip=s.find("//");
	if(skip!=-1){ 	//std::strings::npos
		s.erase(skip);
	}
	std::erase_if(s, [](char c){
    		return c==' '||c=='\t'||c=='\r';
	});
	if(s.empty()||s[0]=='('){
		return "";
	}
	std::string ret="";
	if(s[0]=='@'){  // A instruction
		if(!((s[1]-'0')>=0 && (s[1]-'0')<=9)){
			if(symbolTable.count(s.substr(1))){
				s="@"+std::to_string(symbolTable[s.substr(1)]);
			}else{
				symbolTable[s.substr(1)]=nextAddress;
				s="@"+std::to_string(nextAddress);
				nextAddress++;
			}
		}
		int value=std::stoi(s.substr(1));
    		ret=std::bitset<16>(value).to_string();
	} else {	// C instruction
		std::string dest, comp, jump;
		int compStart=0, compEnd=s.size();
		size_t eq=s.find('=');
		if(eq!=-1){
			dest=s.substr(0, eq);
			compStart=eq+1;
		}
		size_t semi=s.find(';');
		if(semi!=-1){
			jump=s.substr(semi+1);
			compEnd=semi;
		}
		comp=s.substr(compStart, compEnd-compStart);
		ret="111"+compTable[comp]+destTable[dest]+jumpTable[jump];
		// std::cout << ret << std::endl << "Comp : " << compTable[comp] << " " << comp << std::endl;
	}
	romAddress++;
	return ret;
}

void resolveLabel(std::string s){
	size_t skip=s.find("//");
	if(skip!=-1){
		s.erase(skip);
	}
	std::erase_if(s, [](char c){
		return c==' '||c=='\t'||c=='\r';
	});
	if(s.empty()){
		return;
	}
	if(s[0]=='('){	// This is for label
		std::string label=s.substr(1,s.size()-2);
		symbolTable[label]=romAddress;
	}else{		// This is for instruction
		romAddress++;
	}
}

int main(){
	std::string fileName;
	std::getline(std::cin, fileName);
	std::ifstream f1(fileName);
	std::ofstream f2("pgm.hack");
	if(!f1.is_open()){
		std::cerr << "Error in opening input file\n";
		return 1;
	}
	if(!f2.is_open()){
		std::cerr << "Error in opening the file to write\n";
		return 1;
	}
	std::string s;
	while(std::getline(f1, s)){
		resolveLabel(s);
	}
	f1.clear();
	f1.seekg(0, std::ios::beg);
	while(std::getline(f1, s)){
		s=process(s);
		if(s.empty()){
			continue;
		}
		f2 << s << "\n";
	}
	return 0;
}
