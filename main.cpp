#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <thread>
#include <ctime>
#include <sstream>
#include <string>
#include <cstdlib>

struct pop {
	std::string fName;
	std::string lName;
	char gender;
	int birthYear;
	int age;
};

std::vector<pop> population;

std::string femNames[8] = {
	"Annie",
	"Blaire",
	"Chloe",
	"Denise",
	"Emily",
	"Fiona",
	"Gabriela",
	"Hannah"
};

std::string masNames[8] = {
	"Arnold",
	"Billy",
	"Chris",
	"Damian",
	"Earl",
	"Fred",
	"Gabriel",
	"Hunter"
};

std::string lNames[8] = {
	"Jameson",
	"Grayson",
	"Gray",
	"Boothe",
	"Kennedy",
	"Lincoln",
	"Churchill",
	"Jackson"
};

static int random(int min, int max) //range : [min, max]
{
	static bool first = true;
	if (first)
	{
		srand(time(NULL)); //seeding for the first time only!
		first = false;
	}
	return min + rand() % ((max + 1) - min);
}

std::ostream& operator<<(std::ostream& os, const pop& p) {
	os << p.fName << " " << p.lName
		<< " (" << p.gender << ", " << p.age << ")";
	return os;
}

int getYear()
{
	std::time_t t = std::time(nullptr);
	std::tm localTime;
	localtime_s(&localTime, &t);  // thread-safe version on MSVC
	return 1900 + localTime.tm_year;
}

void createPop() {
	pop p;
	if (random(0,1) == 0)
	{
		p.gender = 'M';
		p.fName = masNames[random(0, 7)];
	}
	else
	{
		p.gender = 'F';
		p.fName = femNames[random(0, 7)];
	}
	p.lName = lNames[random(0, 7)];
	p.birthYear = getYear() - random(0, 110);
	p.age = getYear() - p.birthYear;

	population.push_back(p);
}

void game() {
	double gameSpeed = static_cast<double>(random(10, 250)) / 100.0;
	std::string msg1 = "Generating population...";
	std::string msg2 = "Generation successful...";
	std::vector<char> charArray1;
	for (char c : msg1) {
		charArray1.push_back(c);
	}
	std::vector<char> charArray2;
	for (char c : msg2) {
		charArray2.push_back(c);
	}

	std::cout << gameSpeed << "\n";
	for (char c : charArray1) {
		std::cout << c;
		std::this_thread::sleep_for(std::chrono::milliseconds(20));
	}
	std::cout << std::endl;

	for (int i = 0; i < 10; i++)
	{
		for (int i = 0; i < 3; i++)
		{
			std::cout << ".";
			std::this_thread::sleep_for(std::chrono::milliseconds(random(50*gameSpeed, 300*gameSpeed)));
		}
		createPop();
		std::cout << i + 1 << "\n";
	}

	for (char c : charArray2) {
		std::cout << c;
		std::this_thread::sleep_for(std::chrono::milliseconds(20));
	}
	std::cout << std::endl;

	std::this_thread::sleep_for(std::chrono::milliseconds(500));

	std::cout << "How do you wish to sort (0 = age, 1 = gender -> age, 2 = last name -> first name: ";
	int sortLvl;
	std::cin >> sortLvl;
	std::cout << "\n";

	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif

	switch (sortLvl) {
	case 0:
		std::sort(population.begin(), population.end(),
			[](const pop& a, const pop& b) {
				return a.age > b.age; // descending
			});
		break;
	case 1:
		std::sort(population.begin(), population.end(),
			[](const pop& a, const pop& b) {
				if (a.gender == b.gender)
					return a.age > b.age;  // sort by age if same gender
				return a.gender < b.gender; // otherwise sort by gender
			});
		break;
	case 2:
		std::sort(population.begin(), population.end(),
			[](const pop& a, const pop& b) {
				if (a.lName == b.lName)
					return a.fName < b.fName;
				return a.lName < b.lName;
			});
		break;
	}


	for (int i = 0; i < population.size(); i++)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(random(50*gameSpeed, 250*gameSpeed)));
		std::cout << "Gender: " << population[i].gender << "\n"
			<< "lName: " << population[i].lName << "\n"
			<< "fName: " << population[i].fName << "\n"
			<< "birthYear: " << population[i].birthYear << "\n"
			<< "age: " << population[i].age << "\n \n";
	}
}

int main() {

	game();

	return 0;
}