#include <iostream>
#include <fstream>
#include <vector>
#include "dialogue_branch.hh"
#include <unordered_map>
using namespace std;

vector<string> split(const string& input, const char& delimiter)
{
    vector<string> result = { "" };
    bool in_quotes = false;

    for ( char c : input )
    {
        if ( c == '"' )
        {
            in_quotes = not in_quotes;
            continue;
        }

        if ( c == delimiter and not in_quotes )
        {
            result.push_back("");
        }
        else
        {
            result.back().push_back(c);
        }
    }

    return result;
}

bool read_file(string file_name, vector<string> &lines){
    ifstream file_object(file_name);
    if ( not file_object )
    {
        cout << "ERROR_FILE" << endl;
        return false;
    }
    string my_text;

    while (getline(file_object, my_text)){
        lines.push_back(my_text);
    }

    return true;
}


//TODO separate function that takes filename and dialogues map, and
//creates and stores that files dialogue in the map

int main()
{

    vector<string> dialogue_lines = {};
    string starting_line = "";

    string filename = "marttiHash.txt";
    read_file(filename, dialogue_lines);

    //files dialogue
    unordered_map<string, shared_ptr<Dialogue_branch>> dialogue = {};

    //All dialogues
    unordered_map<string, shared_ptr<Dialogue_branch>> dialogues;

    //first pass, create every branch
    //first string is key, second is box text and the rest are choices
    int line_number = 0;
    for (string &l : dialogue_lines){

        vector<string> sep_line = split(l, ';');

        //Capture the first lines key as the starting line for storing this graph later
        if (line_number == 0){
            starting_line = sep_line[0];
        }
        string box_text = sep_line[1];
        shared_ptr<Dialogue_branch> branch = make_shared<Dialogue_branch>(line_number,box_text);
        dialogue[sep_line[0]] = branch;
        line_number += 1;
    }


    //second pass, add choices to branches
    for (string &l : dialogue_lines){
        shared_ptr<Dialogue_branch> current_branch = dialogue[split(l, ';')[0]];

        vector<string> choices = split(l, ';');
        choices.erase(choices.begin(), choices.begin() + 2);

        for (string &c : choices){
            vector<string> choice_parameters = split(c, '_');
            string next_branch = choice_parameters[0];
            string choice_text = choice_parameters[1];
            int relationship_effect = stoi(choice_parameters[2]);

            current_branch->add_choice(dialogue[next_branch],choice_text, relationship_effect);
        }

    }

    //Dialogues are stored in map using their filename as key and the first branch as
    //payload
    dialogues[filename] = dialogue[starting_line];


    shared_ptr<Dialogue_branch> branch = dialogues[filename];
    //
    int score = 0;

    do {
        branch->show_text();
        branch = branch->choose(score);
    }
    while(branch != nullptr);
    
    cout<<""<<endl;
    cout<<"Based on this conversation your relationship score is: "<<score<<endl;


    //This is here only to prevent .exe closing itself before you can read the score
    cout<<""<<endl;
    cout<<"Press anything to exit the application"<<endl;
    std::string input = "";
    getline(std::cin, input);

    return 0;
}
