// Alex Chen
// Lab 5 (Hash)
#include "hash_202.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

// helper function to check if an individual char is hex, so 0-9 or a-f/A-F
bool isHexDigit(char c)
{
    // Check if the character is a digit (0-9), or letter (A-F/a-f)
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}
bool checkHexStr(const string &str)
{
	for (size_t i = 0; i < str.length(); ++i){
		if (!isHexDigit(str[i])) return false; // checking to see if each digit is hexadecimal digit
	}
	return true;
}

//Used Dr. P's methods for converting to hex
int last7Hash(const string &str)
{
	// if str is greater than or = to 7, get last 7 chars
	if (str.length() >= 7){
		string last7 = str.substr(str.length() - 7);
		istringstream sin(last7);
		int num;
		sin >> hex >> num; // convert last 7 digits to int
		return num;
	}
	else{
		// if key is < 7 chars, use whole key
		istringstream sin(str);
		int num;
		sin >> hex >> num;
		return num;
	}
}

int xorHash(string key)
{
	int result = 0;
	for (size_t i = 0; i < key.length(); i += 7){
		string substring = key.substr(i, 7); // get a substring of length 7
		int integer;
		istringstream(substring) >> hex >> integer; // the 7length substring into int
		result ^= integer;                          // xor the integer w/ result
	}

	return result;
}

string Hash_202::Set_Up(size_t table_size, const std::string &fxn, const std::string &collision)
{
	Nprobes = 0;
	Nkeys = 0;

	// error checking for if table is setup/table size is less than 0
	if (!Keys.empty() || !Vals.empty()) return "Hash table already set up";
	if (table_size <= 0) return "Bad table size";
	else{
		Keys.resize(table_size); // resize based on user input
		Vals.resize(table_size);
	}

	// choosing which hash function to use/ if it is an invalid hash function
	if (fxn == "Last7") Fxn = 0;
	else if (fxn == "XOR") Fxn = 1;
	else return "Bad hash function";

	// choosing collision strategy
	if (collision == "Linear" || collision == "L") Coll = 0;
	else if (collision == "Double" || collision == "D") Coll = 1;
	else return "Bad collision resolution strategy";

	return "";
}

string Hash_202::Add(const string &key, const string &val)
{
	// checking for errors/misinputs
	if (Keys.empty() || Vals.empty()) return "Hash table not set up";
	if (!checkHexStr(key)) return "Bad key (not all hex digits)";
	if (key.empty()) return "Empty key";
	if (val.empty()) return "Empty val";

	// verifying whether table is full
	bool full = true;
	for (size_t i = 0; i < Keys.size(); i++){
		if (Keys[i] == "") full = false; // empty slot so not full
	}
	if (full) return "Hash table full";
	for (size_t i = 0; i < Keys.size(); i++){
		if (Keys[i] == key) return "Key already in the table"; // no identical keys
	}

	// calculating index
	int index;
	if (Fxn == 0) index = last7Hash(key) % Keys.size();
	else index = xorHash(key) % Keys.size();

	// recommended by Eric Chtilianov to use counter variables

	int step = 0;

	if (Coll == 0) step = 1; // step is always 1 for linear probing
	else if (Coll == 1){ // double hashing
		if (Fxn == 0) step = xorHash(key) % Keys.size(); // calculate step based off what first function was
		else if (Fxn == 1) step = last7Hash(key) % Keys.size();
		if (step == 0) step = 1; // handle case where step is 0
	}

	int currentIndex = index; // keep track of indices,
	int count = 0;
	while (Keys[currentIndex] != ""){ // while current index is not empty (if empty break)
		count++; // amount of times entering loop is also = Nprobes (credit: Ashley)
		currentIndex = (currentIndex + step) % Keys.size(); // Add step to index to find new index
		if (currentIndex == index && count > 0) return "Cannot insert key"; // case where index is a factor of the table and it is occupied
	}

	// add key-value to the index
	Keys[currentIndex] = key;
	Vals[currentIndex] = val;

	Nprobes += count; // increment Nprobes if no errors occured

	return "";
}

string Hash_202::Find(const string &key)
{
	int index;
	for (size_t i = 0; i < Keys.size(); i++){
		if (Keys[i] == key){
			index = i;
			return Vals[index]; // return val if index is found
		}
	}
	// if no key found, return nothing indicating not in hash table
	return "";
}

void Hash_202::Print() const
{
	for (size_t i = 0; i < Keys.size(); i++){
		if (!Keys[i].empty()){
			cout << right << setw(5) << i << " " << Keys[i] << " " << Vals[i] << endl;
		}
	}
}

size_t Hash_202::Total_Probes()
{
	if (Keys.empty() || Vals.empty()) return 0; // if Keys or Vals empty, no probes
	return Nprobes; // return Nprobes if not empty
}
