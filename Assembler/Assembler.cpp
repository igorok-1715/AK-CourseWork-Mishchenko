#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <cctype>
#include <stdexcept>

#include "Architecture.h"
#include "Instruction.h"

using namespace std;
using namespace Architecture;

const map<string, Opcode> opcodeTable =
{
    {"ADD", Opcode::ADD},
    {"NAND", Opcode::NAND},
    {"LW", Opcode::LW},
    {"SW", Opcode::SW},
    {"BEQ", Opcode::BEQ},
    {"JALR", Opcode::JALR},
    {"HALT", Opcode::HALT},
    {"NOOP", Opcode::NOOP},

    {"DIV", Opcode::DIV},
    {"XADD", Opcode::XADD},
    {"XIDIV", Opcode::XIDIV},

    {"AND", Opcode::AND},
    {"XOR", Opcode::XOR},
    {"CMPL", Opcode::CMPL},

    {"JMAE", Opcode::JMAE},
    {"JMLE", Opcode::JMLE},

    {"SBB", Opcode::SBB},
    {"BT", Opcode::BT},
    {"RCR", Opcode::RCR},

    {"SETBR", Opcode::SETBR},
    {"DIV_BR", Opcode::DIV_BR},
    {"AND_BR", Opcode::AND_BR},
    {"XOR_BR", Opcode::XOR_BR}
};

struct SourceLine
{
    int lineNumber = 0;
    int address = 0;

    string label;
    string operation;

    vector<string> operands;
};

string ToUpper(string value)
{
    for (char& c : value)
        c = static_cast<char>(
            toupper(static_cast<unsigned char>(c))
            );

    return value;
}

bool IsOperation(const string& value)
{
    string name = ToUpper(value);

    return name == ".FILL" ||
        opcodeTable.count(name) != 0;
}

bool IsValidLabel(const string& label)
{
    if (label.empty() || label.size() > 6)
        return false;

    if (!isalpha(static_cast<unsigned char>(label[0])))
        return false;

    for (char c : label)
    {
        if (!isalnum(static_cast<unsigned char>(c)))
            return false;
    }

    return true;
}

bool TryParseNumber(const string& value, int& result)
{
    try
    {
        size_t position = 0;

        result = stoi(value, &position, 10);

        return position == value.size();
    }
    catch (...)
    {
        return false;
    }
}

int ParseRegister(string value)
{
    if (!value.empty() &&
        (value[0] == 'R' || value[0] == 'r'))
    {
        value.erase(0, 1);
    }

    int reg;

    if (!TryParseNumber(value, reg))
        throw runtime_error("Invalid register: " + value);

    ValidateRegister(reg);

    return reg;
}

int ResolveValue(
    const string& value,
    const map<string, int>& labels)
{
    int number;

    if (TryParseNumber(value, number))
        return number;

    auto it = labels.find(value);

    if (it == labels.end())
        throw runtime_error("Undefined label: " + value);

    return it->second;
}

void CheckOperandCount(
    const SourceLine& line,
    size_t expected)
{
    if (line.operands.size() != expected)
    {
        throw runtime_error(
            "Invalid operand count for " + line.operation
        );
    }
}

SourceLine ParseLine(
    string text,
    int lineNumber,
    int address)
{
    SourceLine result;

    result.lineNumber = lineNumber;
    result.address = address;

    size_t comment = text.find_first_of(";#");

    if (comment != string::npos)
        text.erase(comment);

    comment = text.find("//");

    if (comment != string::npos)
        text.erase(comment);

    for (char& c : text)
    {
        if (c == ',')
            c = ' ';
    }

    istringstream input(text);

    vector<string> tokens;
    string token;

    while (input >> token)
        tokens.push_back(token);

    if (tokens.empty())
        return result;

    size_t index = 0;

    if (tokens[0].back() == ':')
    {
        result.label = tokens[0];

        result.label.pop_back();
        if (!IsValidLabel(result.label))
        {
            throw runtime_error("Invalid label: " + result.label);
        }
        index++;
    }
    else if (!IsOperation(tokens[0]))
    {
        if (tokens.size() < 2 ||
            !IsOperation(tokens[1]))
        {
            throw runtime_error(
                "Unknown operation: " + tokens[0]
            );
        }

        result.label = tokens[0];
        index++;
    }

    if (!result.label.empty() &&
        !IsValidLabel(result.label))
    {
        throw runtime_error(
            "Invalid label: " + result.label
        );
    }

    if (index >= tokens.size())
        return result;

    result.operation = ToUpper(tokens[index++]);

    if (!IsOperation(result.operation))
    {
        throw runtime_error(
            "Unknown operation: " + result.operation
        );
    }

    while (index < tokens.size())
        result.operands.push_back(tokens[index++]);

    return result;
}

vector<SourceLine> FirstPass(
    const string& filename,
    map<string, int>& labels)
{
    ifstream input(filename);

    if (!input)
        throw runtime_error("Cannot open source file");

    vector<SourceLine> lines;

    string text;

    int lineNumber = 0;
    int address = 0;

    while (getline(input, text))
    {
        lineNumber++;

        try
        {
            SourceLine line = ParseLine(
                text, lineNumber, address
            );

            if (!line.label.empty())
            {
                if (labels.count(line.label))
                {
                    throw runtime_error(
                        "Duplicate label: " + line.label
                    );
                }

                if (address >= MEMORY_WORDS)
                    throw runtime_error("Label outside memory");

                labels[line.label] = address;
            }

            if (line.operation.empty())
                continue;

            lines.push_back(line);

            if (line.operation == ".FILL")
            {
                address++;
            }
            else
            {
                Opcode opcode = opcodeTable.at(
                    line.operation
                );

                address += GetInstructionWordCount(opcode);
            }

            if (address > MEMORY_WORDS)
                throw runtime_error("Program exceeds memory");
        }
        catch (const exception& error)
        {
            throw runtime_error(
                "Line " + to_string(lineNumber) +
                ": " + error.what()
            );
        }
    }

    if (lines.empty())
        throw runtime_error("Empty source program");

    return lines;
}

EncodedInstruction AssembleInstruction(
    const SourceLine& line,
    const map<string, int>& labels)
{
    if (line.operation == ".FILL")
    {
        CheckOperandCount(line, 1);

        int value = ResolveValue(
            line.operands[0], labels
        );

        if (value < SIGNED_MIN || value > UNSIGNED_MAX)
            throw runtime_error(".fill value out of range");

        EncodedInstruction result;

        result.firstWord = static_cast<Word>(value);

        return result;
    }

    Opcode opcode = opcodeTable.at(line.operation);

    InstructionType type = GetInstructionType(opcode);

    switch (type)
    {
    case InstructionType::R:
    {
        CheckOperandCount(line, 3);

        return EncodeR(
            opcode,
            ParseRegister(line.operands[0]),
            ParseRegister(line.operands[1]),
            ParseRegister(line.operands[2])
        );
    }

    case InstructionType::I:
    {
        CheckOperandCount(line, 3);

        int offset;

        bool numeric = TryParseNumber(
            line.operands[2], offset
        );

        if (!numeric)
        {
            offset = ResolveValue(
                line.operands[2], labels
            );

            if (opcode == Opcode::BEQ ||
                opcode == Opcode::JMAE ||
                opcode == Opcode::JMLE)
            {
                offset -= line.address +
                    GetInstructionWordCount(opcode);
            }
        }

        return EncodeI(
            opcode,
            ParseRegister(line.operands[0]),
            ParseRegister(line.operands[1]),
            offset
        );
    }

    case InstructionType::J:
    {
        CheckOperandCount(line, 2);

        return EncodeJ(
            opcode,
            ParseRegister(line.operands[0]),
            ParseRegister(line.operands[1])
        );
    }

    case InstructionType::O:
    {
        CheckOperandCount(line, 0);

        return EncodeO(opcode);
    }

    case InstructionType::B:
    {
        CheckOperandCount(line, 1);

        return EncodeB(
            opcode,
            ParseRegister(line.operands[0])
        );
    }

    case InstructionType::BR:
    {
        CheckOperandCount(line, 3);

        int offset;

        if (!TryParseNumber(line.operands[1], offset))
        {
            throw runtime_error(
                "BR offset must be numeric"
            );
        }

        return EncodeBR(
            opcode,
            ParseRegister(line.operands[0]),
            offset,
            ParseRegister(line.operands[2])
        );
    }
    }

    throw runtime_error("Unknown instruction format");
}

vector<Word> SecondPass(
    const vector<SourceLine>& lines,
    const map<string, int>& labels)
{
    vector<Word> machineCode;

    cout << "\nASSEMBLY LISTING\n";

    cout << left
        << setw(10) << "Line"
        << setw(10) << "Address"
        << setw(15) << "Operation"
        << setw(12) << "Word 1"
        << "Word 2\n";

    cout << "--------------------------------------------------------\n";

    for (const SourceLine& line : lines)
    {
        try
        {
            EncodedInstruction encoded =
                AssembleInstruction(line, labels);

            machineCode.push_back(encoded.firstWord);

            if (encoded.wordCount == 2)
                machineCode.push_back(encoded.secondWord);

            cout << left
                << setw(10) << line.lineNumber
                << setw(10) << line.address
                << setw(15) << line.operation
                << setw(12) << encoded.firstWord;

            if (encoded.wordCount == 2)
                cout << encoded.secondWord;
            else
                cout << "-";

            cout << endl;
        }
        catch (const exception& error)
        {
            throw runtime_error(
                "Line " + to_string(line.lineNumber) +
                ": " + error.what()
            );
        }
    }

    return machineCode;
}

void PrintLabelTable(const map<string, int>& labels)
{
    cout << "\nLABEL TABLE\n";

    cout << left
        << setw(15) << "Label"
        << "Address\n";

    cout << "-------------------------\n";

    for (const auto& item : labels)
    {
        cout << left
            << setw(15) << item.first
            << item.second << endl;
    }
}

void SaveMachineCode(
    const string& filename,
    const vector<Word>& machineCode)
{
    ofstream output(filename);

    if (!output)
        throw runtime_error("Cannot create output file");

    for (Word word : machineCode)
        output << word << endl;

    if (!output)
        throw runtime_error("Cannot write output file");
}

int main(int argc, char* argv[])
{
    cout << "====================================================\n";
    cout << "              COMPUTER ARCHITECTURE\n";
    cout << "                   COURSE WORK\n";
    cout << "                    VARIANT 15\n";
    cout << "              Mishchenko I. V. KI-303\n";
    cout << "                TWO-PASS ASSEMBLER\n";
    cout << "====================================================\n";

    string inputFile;
    string outputFile;

    if (argc == 3)
    {
        inputFile = argv[1];
        outputFile = argv[2];
    }
    else if (argc == 1)
    {
        cout << "\nInput assembly file: ";
        getline(cin, inputFile);

        cout << "Output machine code file: ";
        getline(cin, outputFile);
    }
    else
    {
        cerr << "Usage: Assembler input.asm output.mc\n";
        return 1;
    }

    try
    {
        if (inputFile == outputFile)
            throw runtime_error("Input and output must differ");

        map<string, int> labels;

        vector<SourceLine> lines =
            FirstPass(inputFile, labels);

        cout << "\nPASS 1: SUCCESS\n";

        PrintLabelTable(labels);

        vector<Word> machineCode =
            SecondPass(lines, labels);

        cout << "\nPASS 2: SUCCESS\n";

        SaveMachineCode(outputFile, machineCode);

        cout << "\nMachine words: "
            << machineCode.size()
            << " / " << MEMORY_WORDS << endl;

        cout << "Memory used: "
            << machineCode.size() * WORD_BYTES
            << " bytes\n";

        cout << "Output file: " << outputFile << endl;

        cout << "\nASSEMBLY COMPLETED SUCCESSFULLY\n";

        return 0;
    }
    catch (const exception& error)
    {
        cerr << "\nASSEMBLY ERROR: "
            << error.what() << endl;

        return 1;
    }
}
