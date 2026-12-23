#ifndef DIALOGUE_BRANCH_HH
#define DIALOGUE_BRANCH_HH
#include <memory>
#include <vector>
#include <iostream>

class Dialogue_branch
{
public:
    struct Dialogue_choice{
        std::shared_ptr<Dialogue_branch> next_;
        std::string choice_text_;
        int relationship_effect;
    };

    Dialogue_branch(int id, const std::string& text);
    virtual ~Dialogue_branch();
    int get_id();
    void show_text();
    std::shared_ptr<Dialogue_branch> choose(int &score);
    void add_choice(std::shared_ptr<Dialogue_branch> next_branch, std::string choice_text, int effect);
private:
    int ID_;
    int choices_amount_ = 0;
    std::string dialogue_text_;
    std::vector<Dialogue_choice> choices_;

};



#endif // DIALOGUE_BRANCH_HH
