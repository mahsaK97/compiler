#include <iostream>
#include <stdexcept>
#include <string>

#include "../Include/Lexer.h"
#include "../Include/Token.h"

Lexer::Lexer(std::string source)
{
    this->source= source;

}


std::vector<Token> Lexer::scanTokens()
{
    start = 0;
    current = 0;
    line = 1;
    tokens.clear();


    while(!IsAtEnd())
    {
        start = current;
        scanToken();

    }

    tokens.push_back(

                     Token(
                           Token_type::END_OF_FILE,
                           "",
                           "",
                           line
                           )
                     );


    return tokens;
}


bool Lexer::IsAtEnd()
{
    return current >= source.length();
}


char Lexer::advance()
{
    return source[current++];
}


char Lexer::peek()
{
    if(IsAtEnd())
    {
        return '\0';
    }

    return source[current];
}



char Lexer::peekNext()
{
    if(current +1 >= source.length())
    {
        return '\0';
    }

    return source[current+1];
}


bool Lexer::match(char excepeted)
{
    if(IsAtEnd())
    {
        return false;
    }


    if(source[current]!= excepeted)
    {
        return false;
    }

    current++;
    return true;
}

void Lexer::AddToken(Token_type type, std::string literal)
{
    std::string text = source.substr(start, current- start);

    tokens.push_back
    (
       Token
       (
         type,
         text,
         literal,
         line
        )
     );
}

void Lexer::scanToken()
{
    char c = advance();



    if(IsDigit(c))
    {
        Number();
        return;
    }

    if(IsAlpha(c))
    {
        Identifier();
        return;
    }


    switch (c)
    {
         case '(':
                AddToken(Token_type::LEFT_PAREN);
                break;

         case ')':
                AddToken(Token_type::RIGHT_PAREN);
                break;

         case '{':
            AddToken(Token_type::LEFT_BRACE);
            break;

         case '}':
            AddToken(Token_type::RIGHT_BRACE);
            break;

         case '[':
            AddToken(Token_type::LEFT_BRACKET);
            break;

         case ']':
            AddToken(Token_type::RIGHT_BRACKET);
            break;

         case ';':
            AddToken(Token_type::SEMICOLON);
            break;

         case ',':
            AddToken(Token_type::COMMA);
            break;

         case '+':
            AddToken(Token_type::PLUS);
            break;

         case '-':
            AddToken(Token_type::MINUS);
            break;

        case '*':
            AddToken(Token_type::STAR);
            break;

        case '/':
            if(match('/'))
            {
                while(peek() !='\n' && !IsAtEnd())
                {
                    advance();
                }
            }

            else
            {
                   AddToken(Token_type::SLASH);
            }

            break;

        case ' ':
        case '\t':
        case '\r':
            break;

        case '\n':
            line++;
            break;


        case '!':
            AddToken(match('=') ?Token_type::BANG_EQUAL
                     :Token_type::BANG);
            break;

        case '=':
            AddToken(match('=') ?Token_type::EQUAL_EQUAL
                     :Token_type::EQUAL);
            break;

        case '>':
            AddToken(match('=') ?Token_type::GREATER_EQUAL
                     :Token_type::GREATER);
            break;

        case '<':
            AddToken(match('=') ?Token_type::LESS_EQUAL
                     :Token_type::LESS);
            break;

        case '&':
            if(match('&'))
            {
                AddToken(Token_type::AND_AND);
            }

             else
            {
                throw std::runtime_error("Unexpected '&' at line "
                 + std::to_string(line)
                 + " did you mean '&&'?");
            }

            break;

        case '|':
           if(match('|'))
           {
               AddToken(Token_type::OR_OR);
           }


            else
           {
                throw std::runtime_error("Unexpected '|' at line "
                +std::to_string(line)
                +" (did you mean '||'?)");
           }
             break;

        case '"':
            String();
            break;


        default:
            throw std::runtime_error("Unexpected character '"
                                + std::string(1,c) +
                                "' at line " + std::to_string(line));


    }

}



bool Lexer::IsAlpha(char c)
{
    return(c>='a' && c <='z') ||
          (c>= 'A' && c <= 'Z') ||
          c == '_';
}


bool Lexer::IsAlphaNumber(char c)
{
    return IsAlpha(c) || IsDigit(c);
}


bool Lexer::IsDigit(char c)
{
    return (c>='0' && c<='9');
}


void Lexer::Number()
{
    while(IsDigit(peek()))
    {
        advance();
    }

    if(peek() == '.' && IsDigit(peekNext()))
    {
        advance();



        while(IsDigit(peek()))
        {
             advance();
        }
    }

   AddToken(Token_type::NUMBER_TYPE);


}

void Lexer::String()
{
    while(peek() != '"' && !IsAtEnd())
    {
        if(peek() == '\n')
        {
            line++;
        }

        advance();

    }

    if(IsAtEnd())
       {
           throw std::runtime_error("Unterminated string at line "
           + std::to_string(line));

       }

       advance();


       std::string value = source.substr(
                                         start +1,
                                         current -start - 2
                                         );
        AddToken(Token_type::STRING,value);
}



void Lexer::Identifier()
{
    while(IsAlphaNumber(peek()))
    {
        advance();
    }

    std::string text = source.substr(
                                     start,
                                     current - start
                                     );



    if(text == "let")
       {
           AddToken(Token_type::LET);
       }

    else if(text == "string")
    {
        AddToken(Token_type::STRING_TYPE);
    }

    else if(text == "number")
    {
        AddToken(Token_type::NUMBER);
    }

    else if(text == "bool")
    {
        AddToken(Token_type::BOOL);
    }

    else if(text == "function")
    {
        AddToken(Token_type::FUNCTION);
    }

    else if(text == "return")
    {
        AddToken(Token_type::RETURN);
    }
    else if(text == "print")
    {
        AddToken(Token_type::PRINT);
    }
    else if(text == "if")
    {
        AddToken(Token_type::IF);
    }
    else if(text == "else")
    {
        AddToken(Token_type::ELSE);
    }
    else if(text == "while")
    {
        AddToken(Token_type::WHILE);
    }

    else if(text == "true")
    {
        AddToken(Token_type::TRUE);
    }
    else if(text == "false")
    {
        AddToken(Token_type::FALSE);
    }

    else
    {
        AddToken(Token_type::IDENTIFIER);
    }

}








