#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>
#include <cstddef>

#include "Lexer.h"
#include "Token.h"

namespace
{
    std::vector<Token> Scan(const std::string &source)
    {
        Lexer lexer(source);
        return lexer.scanTokens();
    }

    std::vector<Token_type> Types(const std::string &source)
    {
        std::vector<Token_type> result;
        for(const auto &token : Scan(source))
        {
            result.push_back(token.type);
        }

        return result;
    }
}


TEST(LexerTest, EmptySourceGivesOnlyEndOfFile)
{
    auto tokens= Scan("");
    ASSERT_EQ(tokens.size(), 1u);
    EXPECT_EQ(tokens[0].type, Token_type::END_OF_FILE);
}

TEST(LexerTest, SimpleAssignment)
{
    auto tokens = Scan("let x = 54;");

    std::vector<Token_type> expected =
    {
        Token_type::LET,
        Token_type::IDENTIFIER,
        Token_type::EQUAL,
        Token_type::NUMBER,
        Token_type::SEMICOLON,
        Token_type::END_OF_FILE
    };

    ASSERT_EQ(tokens.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i)
    {
        EXPECT_EQ(tokens[i].type, expected[i]) << "token index " << i;
    }

    EXPECT_EQ(tokens[1].lexeme, "x");
    EXPECT_EQ(tokens[3].lexeme, "54");
}

TEST(LexerTest, SingleCharacterTokens)
{
    std::vector<Token_type> expected = {
        Token_type::LEFT_PAREN, Token_type::RIGHT_PAREN,
        Token_type::LEFT_BRACE, Token_type::RIGHT_BRACE,
        Token_type::LEFT_BRACKET, Token_type::RIGHT_BRACKET,
        Token_type::COMMA, Token_type::SEMICOLON,
        Token_type::PLUS, Token_type::MINUS,
        Token_type::STAR, Token_type::SLASH,
        Token_type::END_OF_FILE};

    EXPECT_EQ(Types("(){}[],;+-*/"), expected);
}

TEST(LexerTest, OneAndTwoCharacterOperators)
{
    std::vector<Token_type> expected = {
        Token_type::BANG, Token_type::BANG_EQUAL,
        Token_type::EQUAL, Token_type::EQUAL_EQUAL,
        Token_type::LESS, Token_type::LESS_EQUAL,
        Token_type::GREATER, Token_type::GREATER_EQUAL,
        Token_type::AND_AND, Token_type::OR_OR,
        Token_type::END_OF_FILE};

    EXPECT_EQ(Types("! != = == < <= > >= && ||"), expected);
}

TEST(LexerTest, Keywords)
{
    std::vector<Token_type> expected = {
        Token_type::LET, Token_type::STRING_TYPE, Token_type::BOOL,
        Token_type::FUNCTION, Token_type::RETURN, Token_type::PRINT,
        Token_type::IF, Token_type::ELSE, Token_type::WHILE,
        Token_type::TRUE, Token_type::FALSE,
        Token_type::END_OF_FILE};

    EXPECT_EQ(Types("let string bool function return print if else while true false"),
              expected);
}

// The grammar has a "number" type keyword and Token.h has NUMBER_TYPE for it.
TEST(LexerTest, NumberKeywordIsTypeKeyword)
{
    auto tokens = Scan("number");
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].type, Token_type::NUMBER_TYPE);
}

TEST(LexerTest, IdentifiersAreNotKeywords)
{
    auto tokens = Scan("letter _tmp x1 iffy");
    ASSERT_EQ(tokens.size(), 5u);
    for (size_t i = 0; i < 4; ++i)
    {
        EXPECT_EQ(tokens[i].type, Token_type::IDENTIFIER) << "token index " << i;
    }
    EXPECT_EQ(tokens[0].lexeme, "letter");
    EXPECT_EQ(tokens[1].lexeme, "_tmp");
}

TEST(LexerTest, IntegerAndDecimalNumbers)
{
    auto tokens = Scan("42 3.14");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0].type, Token_type::NUMBER);
    EXPECT_EQ(tokens[0].lexeme, "42");
    EXPECT_EQ(tokens[1].type, Token_type::NUMBER);
    EXPECT_EQ(tokens[1].lexeme, "3.14");
}

TEST(LexerTest, StringLiteralKeepsQuotesInLexemeAndNotInLiteral)
{
    auto tokens = Scan("\"hello world\"");
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].type, Token_type::STRING);
    EXPECT_EQ(tokens[0].lexeme, "\"hello world\"");
    EXPECT_EQ(tokens[0].literal, "hello world");
}

TEST(LexerTest, CommentsAreSkipped)
{
    auto tokens = Scan("1 // this is ignored\n2");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_EQ(tokens[0].lexeme, "1");
    EXPECT_EQ(tokens[1].lexeme, "2");
}

TEST(LexerTest, SlashAloneIsDivision)
{
    EXPECT_EQ(Types("8 / 2"),
              (std::vector<Token_type>{Token_type::NUMBER, Token_type::SLASH,
                                       Token_type::NUMBER, Token_type::END_OF_FILE}));
}

TEST(LexerTest, TracksLineNumbers)
{
    auto tokens = Scan("a\nb\n\nc");
    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[0].line, 1);
    EXPECT_EQ(tokens[1].line, 2);
    EXPECT_EQ(tokens[2].line, 4);
}

TEST(LexerTest, ScanTokensCanBeCalledTwice)
{
    Lexer lexer("let a = 1;");
    auto first = lexer.scanTokens();
    auto second = lexer.scanTokens();
    EXPECT_EQ(first.size(), second.size());
}

TEST(LexerTest, SingleAmpersandThrows)
{
    EXPECT_THROW(Scan("a & b"), std::runtime_error);
}

TEST(LexerTest, SinglePipeThrows)
{
    EXPECT_THROW(Scan("a | b"), std::runtime_error);
}

TEST(LexerTest, UnknownCharacterThrows)
{
    EXPECT_THROW(Scan("let x = @;"), std::runtime_error);
}

TEST(LexerTest, UnterminatedStringThrows)
{
    EXPECT_THROW(Scan("\"never closed"), std::runtime_error);
}


