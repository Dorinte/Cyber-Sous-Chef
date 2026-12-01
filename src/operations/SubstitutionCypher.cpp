#include "SubstitutionCypher.h"
#include <map>

//takes in 2 strings and a bool
//from string "ab" to string "xY" means a -> x and b -> Y
//if bool is true then it will accout for upper v lower case
//if bool == true then A -> X and B -> y
//if bool == false then A -> A and B -> B
std::string SubstitutionCypher::transform(std::string input, std::vector<OptionValue> values) {
    std::string from = get_option_value<std::string>("From String", values);
    std::string to = get_option_value<std::string>("To String", values);
    bool casing = get_option_value<bool>("Include Casing", values);
    if(to.length() != from.length())
        throw std::runtime_error("Substitution strings must be the same length");

    std::map<char, char> substitution;
    for(int i = 0; i < to.length(); i ++){
        substitution[from[i]] = to[i];
        if(!casing){ continue; }
        if(((to[i] >= 'a' && to[i] <= 'z') || (to[i] >= 'A' && to[i] <= 'Z')) && ((from[i] >= 'a' && from[i] <= 'z') || (from[i] >= 'A' && from[i] <= 'Z'))){
            if(from[i] <= 'Z'  && to[i] <= 'Z'){
                substitution[(char) (from[i] + 32)] = (char) (to[i] + 32);
            }else if (from[i] >= 'a' && to[i] >= 'a'){
                substitution[(char) (from[i] - 32)] = (char) (to[i] - 32);
            }else if (to[i] > from[i]){
                substitution[(char) (from[i] + 32)] = (char) (to[i] - 32);
            }else if (to[i] < from[i]){
                substitution[(char) (from[i] - 32)] = (char) (to[i] + 32);
            }
        }
    }

    for(int i = 0; i < input.length(); i++){
        try{
            input[i] = substitution.at(input[i]);
        }catch(std::out_of_range a){
            continue;
        }
    }

    return input;
}
