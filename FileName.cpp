#include <iostream>
#include <string>
#include <cstdint>
#include <vector>

#include <fstream>

struct Basic {//for first define?
	std::string Word = "NULL";
	std::intmax_t Value;
};

struct Block {
	std::intmax_t No = -1;
	Basic B;
	std::vector<Basic> Aliases;
};

int main() {
	std::string BASName = "./GosBasic.bas";

	std::ifstream ifs(BASName);

	std::string Tmp1;
	std::string Tmp2;


	std::vector<Basic> Basics;
	std::vector<Block> Lib;
	std::intmax_t c = 0;
	std::vector<Basic> CodeLine;

	Basic Bash{ "Bash",0 };//this is system caller by bash words.
	Basics.push_back(Bash);
	do {
		ifs >> Tmp1;
		if(Tmp1[0]=='#'){
			ifs >> Tmp1;
			ifs >> Tmp2;
			Basics.push_back({ Tmp1,std::atoll(Tmp2.c_str()) });
			continue;
		}

		if (Tmp1[0] == '@') {
			ifs >> Tmp2;
			Tmp1.erase(Tmp1.begin());
			if (Tmp2[0] == '{') { Tmp2 = "0"; }//do you think it master find this time to 1 or 0.
			Block B;
			Basic Ba{ Tmp1,std::atoll(Tmp2.c_str()) };
			std::vector<Basic> Bas;
			do {
				Basic T;
				ifs >> Tmp1;
				if (Tmp1[0] == '}') { break; }
				ifs >> Tmp2;
				T.Word = Tmp1;
				T.Value = std::atoll(Tmp2.c_str());
				Bas.push_back(T);
			} while (true);

			B.B = Ba;
			B.Aliases = Bas;
			B.No = c++;

			Lib.push_back(B);
		}

		if (std::isalpha(Tmp1[0])) {
			//ifs >> Tmp1;
			ifs >> Tmp2;
			CodeLine.push_back({ Tmp1,std::atoll(Tmp2.c_str()) });
		}

	} while (!ifs.eof());

	//end persor.

	std::intmax_t Score = 0;

	for (std::size_t i = 0; i < CodeLine.size(); i++) {
		bool F = false;
		for (std::size_t j = 0; j < Basics.size(); j++) {
			if (CodeLine[i].Word == Basics[j].Word) {
				Score = Basics[j].Value + CodeLine[i].Value;
				F = true;
				break;
			}
		}
		if (!F) { std::cout << CodeLine[i].Word << ":Not Found. in basic." << std::endl; }
		for (std::size_t j = 0; j < Lib.size(); j++) {
			if (CodeLine[i].Word == Lib[j].B.Word) {
				Score = Lib[j].B.Value + CodeLine[i].Value;
				std::cout << CodeLine[i].Word << ":Found. in basix." << std::endl;
				F = true;
				break;
			}

		}
		if (!F) { std::cout << CodeLine[i].Word << ":Not Found. in basix." << std::endl; }
	}

	std::cout << "Score:" << Score << std::endl;
	std::cout << "conjection FAILED!!!" << std::endl;
}