#include "dialogue_branch.hh"

Dialogue_branch::Dialogue_branch(int id, const std::string& text):
    ID_(id), dialogue_text_(text)
{
}

Dialogue_branch::~Dialogue_branch()
{
}

int Dialogue_branch::get_id()
{
    return ID_;
}


void Dialogue_branch::show_text()
{
    std::cout<<dialogue_text_<<std::endl;
}

//TODO SEPARATE INPUT AND OUTPUT FROM FETCHING BRANCES
//CREATE A NPC CLASS THAT HAS THEIR DIALOGUES AND SCORE STORED

std::shared_ptr<Dialogue_branch> Dialogue_branch::choose(int &score){

    if (choices_amount_ == 0){
        return nullptr;
    }
    int choice_num = 1;
    for (Dialogue_choice &choice : choices_){
        std::cout<<choice_num<<". "<<choice.choice_text_<<std::endl;
        choice_num += 1;
    }

    while (true){
        std::cout<<">>> ";
        std::string input = "";
        getline(std::cin, input);

        try{
            int int_input = stoi(input);
            if(int_input >= 1 && int_input <= int(choices_amount_)){
                score += choices_[int_input-1].relationship_effect;
                return choices_[int_input-1].next_;
            } else {
                std::cout<<"Please input integer between 1 and "<<choices_amount_<<std::endl;
            }
        } catch(...) {
            std::cout<<"Please input integer between 1 and"<<choices_amount_<<std::endl;

        }


    }
}

void Dialogue_branch::add_choice(std::shared_ptr<Dialogue_branch> next_branch, std::string choice_text, int effect)
{

    Dialogue_choice choice;
    choice.next_ = next_branch;
    choice.choice_text_ = choice_text;
    choice.relationship_effect = effect;
    choices_.push_back(choice);
    choices_amount_ += 1;

}
