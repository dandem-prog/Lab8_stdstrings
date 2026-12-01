/*
Строка состоит из слов, разделенных пробелами. Поместить в начало
строки слова, содержащие только цифры, а затем – все остальные слова.
Порядок слов внутри заданных групп не должен изменяться.
*/
#include <iostream>
#include <string>
struct word{
	size_t pos = 0;
	size_t lenght = 0;
	std::string str;
	std::string tail;
};
void Enter_str(std::string& str) {
	std::getline(std::cin, str);
}
word Find_word(std::string &str,std::string &delim,size_t &pos) {
	word word_str;

	size_t start_pos = str.find_first_not_of(delim, pos);
	if (start_pos == std::string::npos) return word_str;
	
	size_t end_pos = str.find_first_of(delim, start_pos);
	if (end_pos == std::string::npos) end_pos = str.length();

	word_str.lenght = end_pos - start_pos;
	word_str.pos = start_pos;
	word_str.str = str.substr(start_pos, word_str.lenght);
	word_str.tail = str.substr(end_pos, 1);
	if (word_str.tail == "")word_str.tail = " ";
	return word_str;
	
}
bool Is_number(std::string &word) {
	try { 
		stoi(word);
	}
	catch (std::exception) {
		return false;
	}

	size_t result = stoi(word);
	result = std::to_string(result).length();
	if (result != word.length()) return false;
	return true;

}
word Find_num_word(std::string &str, std::string &delim,size_t &pos) {

	word num_str = Find_word(str, delim, pos);
	while (!(Is_number(num_str.str)) && pos < str.length()) {

		pos += num_str.lenght + 1;
		num_str = Find_word(str, delim, pos);
	}
	return num_str;
}
word Find_not_num_word(std::string& str, std::string& delim, size_t &pos) {

	word word_str = Find_word(str, delim, pos);
	while (Is_number(word_str.str)) {
		pos += word_str.lenght + 1;
		word_str = Find_word(str, delim, pos);
	}
	return word_str;
}
void Swap_num_and_word(std::string &str,word num_word, word not_num_word) {

	str.erase(num_word.pos, num_word.lenght + 1);
	str.insert(not_num_word.pos, num_word.tail);
	str.insert(not_num_word.pos, num_word.str);
	

}
void Swap_whole_num_and_words(std::string &str,std::string &delim) {
	
	size_t pos = str.find_first_not_of(delim,0);
	
	word num_word = Find_num_word(str,delim,pos);
	pos = str.find_first_not_of(delim, 0);
	word not_num_word = Find_not_num_word(str,delim,pos);

	while ((num_word.lenght != 0) && (not_num_word.lenght != 0)) {
		if (num_word.pos > not_num_word.pos) {
			Swap_num_and_word(str, num_word, not_num_word);
			not_num_word.pos += not_num_word.lenght;
			not_num_word = Find_not_num_word(str, delim, not_num_word.pos);
			num_word.pos += num_word.lenght;
			num_word = Find_num_word(str, delim, num_word.pos);
		}
		else {
			num_word.pos += num_word.lenght;
			num_word = Find_num_word(str, delim, num_word.pos);
		}
	}

	
}
int main() {

	std::string delim;
	std::string str;
	std::cout << "enter delimeters\n";
	Enter_str(delim);
	std::cout << "enter string\n";
	Enter_str(str);

	Swap_whole_num_and_words(str, delim);
	std::cout << str;

}