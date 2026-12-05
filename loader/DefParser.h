#pragma once

#include <string>
#include <vector>
#include <memory>
#include <sstream>

enum class TokenType : uint8_t;

struct Token
{
    TokenType type;
    std::string_view token;
};

class DefParser
{
public:

    enum FieldType
    {
        _bool,
        _uint8,
        _sint8,
        _uint16,
        _sint16,
        _uint32,
        _sint32,
        _uint64,
        _sint64,
        _float,
        _double,
        _string,
        _enum,
        _struct,
        _link
    };

    struct StructField
    {
        std::string name;
        FieldType fieldType;
        bool isArray = false;
        int fixedArraySize = 0;

        std::string structName;
        std::string enumName;
        std::string linkName;

        // Zero initialized if empty
        std::string dflt;

        // Where defined
        int lineNumber = 1;

        // Only used in editor
        std::vector<std::string> attributes;
        std::string comment;
    };

    struct Struct
    {
        std::string name;
        std::vector<StructField> fields;
        bool isUnion = false;

        // Where defined
        std::string path;
        int lineNumber = 1;

        // Only used in editor
        std::vector<std::string> attributes;
        std::string comment;
    };

    struct Enum
    {
        bool GetLabelIndex(const char* name, uint64_t& index) const
        {
            index = 0;
            while (index < labels.size())
            {
                if (labels[index] == name)
                    return true;
                index++;
            }
            return false;
        }

        bool ContainsLabel(const char* name) const
        {
            size_t index;
            return GetLabelIndex(name, index);
        }

        std::string name;
        std::vector<std::string> labels;

        // Where defined
        std::string path;
        int lineNumber = 1;

        // Only used in editor
        std::vector<std::string> attributes;
        std::string comment;
    };

    bool Parse(const char* fileName);

    const Struct* GetStructByName(const char* name) const;
    const Enum* GetEnumByName(const char* name) const;

    const Struct* GetRootStruct() const { return GetStructByName(m_rootStruct.c_str()); }

    std::string GetRootStructName() const { return m_rootStruct; }

    std::string GetErrorText() const { return m_errorText.str(); }

    // Returns the hash of the schema
    uint64_t GetHash() const;

    // Goes until the first lambda returns false.
    // Returns whether or not any lambdas returned false.
    template <typename LAMBDA>
    bool ForEachStruct(const LAMBDA& lambda) const
    {
        for (const Struct& s : m_structs)
        {
            if (!lambda(s))
                return false;
        }
        return true;
    }

    // Goes until the first lambda returns false.
    // Returns whether or not any lambdas returned false.
    template <typename LAMBDA>
    bool ForEachEnum(const LAMBDA& lambda) const
    {
        for (const Enum& e : m_enums)
        {
            if (!lambda(e))
                return false;
        }
        return true;
    }

private:
    bool ParseStructDef(const char*& cursor, bool isUnion);
    bool ParseEnumDef(const char*& cursor);
    bool ParseDirectiveRoot(const char*& cursor);
    bool ParseDirectiveInclude(const char*& cursor);
    bool ParseNamespacedIdentifier(const char*& cursor, Token& token);

    void GetToken(const char*& cursor, Token& token);

    bool TokenTypeExpected(const Token& token, TokenType expectedType);

    bool SkipWhiteSpaceAndNewlines(const char*& cursor);
    bool SkipWhiteSpaceAndNewlinesAndComments(const char*& cursor);
    bool SkipComments(const char*& cursor);

    void AssignAttributes();

private:

    int m_lineNumber = 1;
    std::ostringstream m_errorText;

    std::string m_path;

    std::string m_rootStruct;

    std::vector<Struct> m_structs;
    std::vector<Enum> m_enums;

    struct TextAtLine
    {
        std::string path;
        int lineNumber;
        std::string text;
    };
    std::vector<TextAtLine> m_comments;
    std::vector<TextAtLine> m_attributes;
};

inline bool IsSigned(DefParser::FieldType fieldType)
{
    return
        fieldType == DefParser::FieldType::_sint8 ||
        fieldType == DefParser::FieldType::_sint16 ||
        fieldType == DefParser::FieldType::_sint32 ||
        fieldType == DefParser::FieldType::_sint64;
}

inline bool IsScalar(DefParser::FieldType fieldType)
{
    return fieldType != DefParser::FieldType::_struct;
}

inline bool IsIntegral(DefParser::FieldType fieldType)
{
    switch (fieldType)
    {
        case DefParser::FieldType::_uint8:
        case DefParser::FieldType::_sint8:
        case DefParser::FieldType::_uint16:
        case DefParser::FieldType::_sint16:
        case DefParser::FieldType::_uint32:
        case DefParser::FieldType::_sint32:
        case DefParser::FieldType::_uint64:
        case DefParser::FieldType::_sint64:
        {
            return true;
        }
    }
    return false;
}
