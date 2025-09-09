#include "Menu.h"
#include <vector>
#include <string>
#include <filesystem>
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <fstream>	


int main(int argc, char** argv) {

	bool isLoad = argc > 1 && std::string(argv[1]) == "-load";
	bool isSilent = isLoad && argc > 2 && std::string(argv[2]) == "-silent";
	bool isSave = argc > 1 && std::string(argv[1]) == "-save";

	// Create an instance of the Menu class and call the displayMenus() method to show the menus
	Menu().displayMenus(isLoad,isSilent,isSave);

}
