#pragma once


#include <iostream>
#include <string>
#include <vector>

using namespace std;
class WordInDocument
{
public:

	string documentName;
	vector <int> position;


	WordInDocument(const string& docNmae) : documentName(docNmae) {};
	WordInDocument(const string& docNmae, int pos) : documentName(docNmae)
	{ position.push_back(pos); };

	void addPosition(int pos){
	    position.push_back(pos);
	}


};

