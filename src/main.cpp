#include <AdsLib/AdsLib.h>
#include <AdsLib/AdsNotificationOOI.h>
#include <AdsLib/AdsVariable.h>

#include <array>
#include <cstring>
#include <iostream>
#include <iomanip>

static void runExample(std::ostream &out)
{
	static const AmsNetId remoteNetId{ 192, 168, 1, 13, 1, 1 };
	static const char remoteIpV4[] = "192.168.1.13";

	bhf::ads::SetLocalAddress({192, 168, 1, 12, 1, 1});
	

	AdsDevice route{ remoteIpV4, remoteNetId, AMSPORT_R0_PLC_TC3 };
    AdsVariable<int16_t> simpleVar{ route, "MAIN.Write" };
    simpleVar = 0;
    for(int i = 0; i < 10000; i += 1){
        simpleVar = simpleVar + 1;
    }
    AdsVariable<int16_t> simpleVar2{ route, "MAIN.Read" };
    std::dec;
    std::cout << simpleVar2 << std::endl;
}

int main()
{
	try {
		runExample(std::cout);
	} catch (const AdsException &ex) {
		std::cout << "Error: " << ex.errorCode << "\n";
		std::cout << "AdsException message: " << ex.what() << "\n";
	} catch (const std::runtime_error &ex) {
		std::cout << ex.what() << '\n';
	}

	std::cout << "Hit ENTER to continue\n";
	std::cin.ignore();
}