#include <iostream>
#include <fstream>
#include <sstream>
#include <optional>
#include <vector>

enum class TokenType
{
    _return,
    int_lit,
    semi
};

struct Token
{
    TokenType type;
    std::optional<std::string> value;
};

std::vector<Token> tokenize(const std::string &str)
{
    std::vector<Token> tokens;
    std::string buff;

    for (int i = 0; i < str.size(); ++i)
    {
        char c = str.at(i);

        if (std::isalpha(c))
        {
            buff.push_back(c);
            i++;
            while (i < str.size() && std::isalnum(str.at(i)))
            {
                buff.push_back(str.at(i));
                i++;
            }
            i--;

            if (buff == "return")
            {
                tokens.push_back({.type = TokenType::_return});
                buff.clear();
                continue;
            }
            else
            {
                std::cerr << "Unknown identifier: " << buff << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        else if (std::isdigit(c))
        {
            buff.push_back(c);
            i++;
            while (i < str.size() && std::isdigit(str.at(i)))
            {
                buff.push_back(str.at(i));
                i++;
            }
            i--;

            tokens.push_back({.type = TokenType::int_lit, .value = buff});
            buff.clear();
            continue;
        }
        else if (c == ';')
        {
            tokens.push_back({.type = TokenType::semi});
        }
        else if (std::isspace(c))
        {
            continue;
        }
    }
    return tokens;
}

std::string tokens_to_asm(const std::vector<Token> &tokens){
    std::string output;
    for (int i = 0; i < tokens.size(); i++)
    {
        const Token& token = tokens.at(i);
        if(token.type == TokenType::_return){
            
        }
    }
    
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Invalid usage! Correct usage :" << std::endl;
        std::cerr << "hydro <filename>" << std::endl;
        return EXIT_FAILURE;
    }

    std::ifstream file(argv[1]);
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    std::vector<Token> tokens = tokenize(content);
    int x = 88;
    std::cout << "Tokens:" << std::endl;

    return EXIT_SUCCESS;
}