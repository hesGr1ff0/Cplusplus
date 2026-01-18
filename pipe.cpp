#include <iostream> //For input/output
#include <sstream> //FOr string stream
#include <vector> //for std::vector
#include <algorithm> //for std::transform, std::reverse


//A stage is a pointer to a function that
// - takes a const std::String reference
// - returns a std::string
using Stage = std::string(*)(const std::string&);

//returns the input unchanged
std::string echo(const std::string& input) {
    return input;
}

//COnverts input string to uppercase
std::string upper(const std::string& input) {
    std::string out = input;
    std::transform(out.begin(), out.end(), out.begin(), toupper);
    return out;
}

//Reserves the input string
std::string reverse_str(const std::string& input) {
    std::string out = input;
    std::reverse(out.begin(), out.end());
    return out;
}

//Splits a string using a delimiter and returns tokens
std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(s);
    std:: string token;
    while (getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;

}

//Returns the function corresponding to a stage name
Stage get_stage(const std::string& name) {
    if(name == "echo") return echo;
    if(name == "upper") return upper;
    if(name == "reverse") return reverse_str;
    return nullptr;
}

int main() {
    std::string command;


    //Prompt the user for a pipeline command
    std::cout << "pipeline> ";
    getline(std::cin, command);

    //Split command by "|"
    auto stages = split(command, '|');

    //Initial data
    std::string data = "hello world";

    //apply for each stage in order
    for(auto& stageName : stages) {

        //Remove whitespace from stage name
        stageName.erase(
            std::remove_if(stageName.begin(), stageName.end(), ::isspace),
            stageName.end()
        );

        //Get function corresponding to stage name
        Stage stage = get_stage(stageName);

        //Handles unknown stage
        if(!stage) {
            std::cerr << "Unknown stage: " << stageName << "\n";
            return 1;
        }

        //apply transformation
        data = stage(data);
    }

    //Outout final result
    std::cout << data << "\n";
}
