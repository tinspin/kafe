#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <cstdio>
#include <stack>
#include <unordered_map>
#include <sstream>

using namespace std;

#define _UTF8 1
#define _Integer 3
#define _Float 4
#define _Long 5
#define _Double 6
#define _Class 7
#define _String 8
#define _Field 9
#define _Method 10
#define _Interface 11
#define _NameAndType 12

uint16_t readShort(const uint8_t* bytes, size_t& offset) {
    uint16_t value = (bytes[offset] << 8 | bytes[offset + 1]);
    offset += 2;
    return value;
}

uint32_t readInt(const uint8_t* bytes, size_t& offset) {
    uint32_t value = (bytes[offset] << 24) | (bytes[offset + 1] << 16) |
                   (bytes[offset + 2] << 8) | bytes[offset + 3];
    offset += 4;
    return value;
}

uint64_t readLong(const uint8_t* bytes, size_t& offset) {
    uint64_t value = (static_cast<uint64_t>(bytes[offset]) << 56) |
                     (static_cast<uint64_t>(bytes[offset + 1]) << 48) |
                     (static_cast<uint64_t>(bytes[offset + 2]) << 40) |
                     (static_cast<uint64_t>(bytes[offset + 3]) << 32) |
                     (static_cast<uint64_t>(bytes[offset + 4]) << 24) |
                     (static_cast<uint64_t>(bytes[offset + 5]) << 16) |
                     (static_cast<uint64_t>(bytes[offset + 6]) << 8) |
                      static_cast<uint64_t>(bytes[offset + 7]);
    offset += 8;
    return value;
}

float readFloat(const uint8_t* bytes, size_t& offset) {
    uint32_t intValue = readInt(bytes, offset);
    float value;
    std::memcpy(&value, &intValue, sizeof(value));
    return value;
}

double readDouble(const uint8_t* bytes, size_t& offset) {
    uint64_t longValue = readLong(bytes, offset);
    double value;
    std::memcpy(&value, &longValue, sizeof(value));
    return value;
}

int id = 1;
size_t length;
uint8_t* name;
bool verbose = true;

string readString(const uint8_t* bytes, size_t& offset) {
    length = readShort(bytes, offset);
    name = new uint8_t[length + 1];
    std::memcpy(name, &bytes[offset], length);
    name[length] = '\0';
    offset += length;
    if(verbose) cout << "utf8 (" << length << ") " << name << " " << id << endl;
    string mystring(name, name + length);
    return mystring;
}

uint8_t* readBytes(const uint8_t* bytes, size_t& offset) {
    length = readInt(bytes, offset);
    name = new uint8_t[length + 1];
    std::memcpy(name, &bytes[offset], length);
    name[length] = '\0';
    offset += length;
/*
    cout << "binary (" << length << ") ";
    for(uint16_t i = 0; i < length; i++) {
        cout << static_cast<int>(name[i]) << " ";
    }
    cout << endl;
*/
    return name;
}

unordered_map<int, string> id_method;
unordered_map<string, int> method_length;
unordered_map<string, uint8_t*> _methods;

int machine(uint8_t* code, int length, stack<int> s, int l[]) {
    size_t i = 0;
    while(i < length) {
        switch(code[i]) {
            case 0: break;
            case 1: cout << "1push " << endl; s.push(0); break;
            case 2: s.push(-1); break;
            case 3: cout << "3push " << endl; s.push(0); break;
            case 4: s.push(1); break;
            case 5: s.push(2); break;
            case 6: s.push(3); break;
            case 7: s.push(4); break;
            case 8: s.push(5); break;
            //case 9: s.push(0l); break;
            //case 10: s.push(1l); break;
            case 11: s.push(0.0f); break;
            case 12: s.push(1.0f); break;
            case 13: s.push(2.0f); break;
            //case 14: s.push(0.0); break;
            //case 15: s.push(1.0); break;
            case 16: cout << "push " << to_string(code[i + 1]) << endl; s.push(code[++i]); break; // byte
            case 17: { int wtf = code[++i] << 8; cout << "push2 " << to_string(wtf + code[i + 1]) << endl; s.push(wtf + code[++i]); break; } // short
            case 18: cout << "IMPLEMENT 18" << endl; break; // constant
            case 19: cout << "IMPLEMENT 19" << endl; break; // constant
            case 26: cout << "pushl0 " << l[0] << endl; s.push(l[0]); break;
            case 27: cout << "pushl1 " << l[1] << endl; s.push(l[1]); break;
            case 59: {
                l[0] = s.top();
                s.pop();
                break;
            }
            case 60: {
                l[1] = s.top();
                s.pop();
                break;
            }
            /*
             * No explicit stack operation either, will see what the compiler generates!
             */
            case 96: { // +
                int i1 = s.top();
                s.pop();
                int i2 = s.top();
                s.pop();
                cout << "push+ " << to_string(i1 + i2) << endl;
                s.push(i1 + i2);
                break;
            }
            case 98: {
                float f1 = s.top();
                s.pop();
                float f2 = s.top();
                s.pop();
                cout << "push+ " << to_string(f1 + f2) << endl;
                s.push(f1 + f2);
                break;
            }
            case 104: { // *
                int i1 = s.top();
                s.pop();
                int i2 = s.top();
                s.pop();
                cout << "push* " << to_string(i1 + i2) << endl;
                s.push(i1 * i2);
                break;
            }
            /*
            ISUB(100) // -
            FSUB(102)
            -IMUL(104) // *
            FMUL(106)
            IDIV(108) // /
            FDIV(110)
            IREM(112) // %
            FREM(114)
            INEG(116)
            FNEG(118)
            ISHL(120) // <<
            ISHR(122) // >>
            IAND(126) // &
            IOR(128)  // |
            IXOR(130) // ^
            IINC(132) // ++/--
            I2F(134)
            L2F(137)
            I2B(145)
            I2C(146)
            I2S(147)
            FCMPL(149)
            FCMPG(150)
            IFEQ(153) // == 0
            IFNE(154) // != 0
            IFLT(155) // <  0
            IFGE(156) // >= 0
            IFGT(157) // >  0
            IFLE(158) // <= 0
            IFCMPEQ(159) // ==
            IFCMPNE(160) // !=
            IFCMPLT(161) // <
            IFCMPGE(162) // >=
            IFCMPGT(163) // >
            IFCMPLE(164) // <=
            IFCMP(165) // ==
            IFCMP(166) // !=
            */
            case 172: {
                int i3 = s.top();
                s.pop();
                //cout << "add " << i3 << " " << s.size() << endl;
                return i3;
            }
            /*
            FRETURN(174)
            -RETURN(177)
            -INVOKEVIRTUAL(182)
            INVOKESPECIAL(183)
            */
            case 177: {
                break;
            }
            case 178: {
                i++;
                i++;
                break; // This should normally load a class
            }
            case 182: {
                int i3 = s.top();
                s.pop();
                cout << "println " << i3 << " " << s.size() << endl;

                while(!s.empty()) {
                    i3 = s.top();
                    cout << to_string(s.top()) << " ";
                    s.pop();
                }

                break;
            }
            case 184: {
                int wtf = code[++i] << 8;
                int pointer = wtf + code[++i];

                string name = id_method[pointer];

                uint8_t* add = _methods[name];
                int len = method_length[name];

                stack<int> stack;
                int local[] = {0, 0, 0, 0};

                //s.push(45);
                //s.push(4);
                //s.push(45);
// TODO: extract () from name and count characters and pop into local...
// TODO: also this part leaks memory like alot!?
                s.pop();
                s.pop();
                local[0] = 45;
                local[1] = 4;

                int i0 = machine(add, len, stack, local);
                cout << "pushret " << to_string(i0) << endl;
                s.push(i0);
                break;
            }
            /*
            INVOKEINTERFACE(185)
            INVOKEDYNAMIC(186)
            NEW(187)
            NEWARRAY(188)
            ANEWARRAY(189)
            ARRAYLENGTH(190)
            IFNULL(198)
            IFNONNULL(199)
            */
            default:
                cout << "unsupported opcode " << to_string(code[i]) << endl;
                break;
        }

        i++;
    }

    return 0;
}

int main(int argc, char** argv) {
    if(argc < 2) {
        cout << "Takes .class file." << endl;
        return 1;
    }

    string path = argv[1];
    ifstream file(path.c_str(), ios::binary);

    if(!file) {
        cout << "Class not found: " << path << endl;
        return 1;
    }

    file.seekg(0, ios::end);
    size_t size = file.tellg();
    file.seekg(0, ios::beg);

    vector<uint8_t> buffer(size);

    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        cout << "Failed read class." << endl;
        return 1;
    }

    size_t offset = 0;
    const uint8_t* bytes = buffer.data();

    if(readInt(bytes, offset) != 0xcafebabe) {
        cout << "Not a Java class." << endl;
        return 1;
    }

    readShort(bytes, offset);
    readShort(bytes, offset);

    //cout << "minor " << readShort(bytes, offset) << endl;
    //cout << "major " << readShort(bytes, offset) << endl;

    size_t count = readShort(bytes, offset);
    string* _names = new string[count];
    unordered_map<int, int> method_id;

    for(uint16_t i = 1; i < count; i++) {
        char tag = bytes[offset++];

        switch(tag) {
            case _UTF8: {
                string _name = readString(bytes, offset);
                _names[id] = _name;
                if(id_method.find(id) != id_method.end()) {
                    id_method[id] = _name;
                }
                id++;
                break;
            }
            case _Integer:
                cout << "int " << readInt(bytes, offset) << " " << id << endl;
                id++;
                break;
            case _Float:
                cout << "float " << readFloat(bytes, offset) << " " << id << endl;
                id++;
                break;
            case _Long:
                cout << "long " << readLong(bytes, offset) << " " << id << endl;
                id++;
                i++;
                break;
            case _Double:
                cout << "double " << readDouble(bytes, offset) << " " << id << endl;
                id++;
                i++;
                break;
            case _Class: {
                int clazz = readShort(bytes, offset);
                if(verbose) cout << "class " << clazz << " " << id << endl;
                id++;
                break;
            }
            case _String: {
                int ref = readShort(bytes, offset);
                cout << "string " << ref << " " << id << endl;
                method_id[ref] = id;
                id_method[id] = to_string(ref) + "-";
                id++;
                break;
            }
            case _Field: {
                int field = readShort(bytes, offset);
                int ref = readShort(bytes, offset);
                if(verbose) cout << "field " << field << "." << ref << " " << id << endl;
                method_id[ref] = id;
                id++;
                break;
            }
            case _Method: {
                int method = readShort(bytes, offset);
                int ref = readShort(bytes, offset);
                if(verbose) cout << "method " << method << "." << ref << " " << id << endl;
                method_id[ref] = id;
                id++;
                break;
            }
            case _Interface:
                cout << "interface " << readShort(bytes, offset) << " " << id << endl;
                cout << "- " << readShort(bytes, offset) << endl;
                id++;
                break;
            case _NameAndType: {
                int nameandtype = readShort(bytes, offset);
                int ref = readShort(bytes, offset);
                string _name = to_string(nameandtype) + "." + to_string(ref);
                if(verbose) cout << "nameandtype " << _name << " " << id << endl;

                int _id = method_id[id];

                //cout << "nameandtype " << _names[nameandtype] << _names[ref] << " " << _id << "/" << id << endl;

                if(_names[nameandtype] + _names[ref] == "") { // Sadly all utf8 are not before nameandtype!!!
                    id_method[_id] = _name;
                    id_method[nameandtype] = "";
                    id_method[ref] = "";
                }
                else {
                    id_method[_id] = _names[nameandtype] + _names[ref];
                }

                id++;
                break;
            }
            default:
                cout << "unsupported tag " << tag << " " << i << " " << id << endl;
                offset += 2;
                id++;
                break;
        }
    }

    readShort(bytes, offset);
    readShort(bytes, offset);
    readShort(bytes, offset);

    size_t interfaces = readShort(bytes, offset);

    for(size_t i = 0; i < interfaces; ++i) {
        cout << "interfaces " << readShort(bytes, offset) << endl;
    }

    size_t fields = readShort(bytes, offset);

    for(size_t i = 0; i < fields; ++i) {
        int access = readShort(bytes, offset);
        int name = readShort(bytes, offset);
        int desc = readShort(bytes, offset);

        size_t _count = readShort(bytes, offset);

        cout << "f access " << access << endl;
        cout << "f name " << name << endl;
        cout << "f descriptor " << desc << endl;
        cout << "f count " << _count << endl;

        for(size_t j = 0; j < _count; ++j) {
            int index = readShort(bytes, offset);
            uint8_t* blabla = readBytes(bytes, offset);

            cout << "f index " << index << endl;
            cout << "f blabla " << blabla << endl;
        }
    }

    size_t methods = readShort(bytes, offset);

    for(size_t i = 0; i < methods; ++i) {
        readShort(bytes, offset);
        short id = readShort(bytes, offset);
        //cout << "m name " << id << endl;
        short def = readShort(bytes, offset);

        size_t _count = readShort(bytes, offset);

        for(size_t j = 0; j < _count; ++j) {
            readShort(bytes, offset);
            uint8_t* _bytes = readBytes(bytes, offset);
            size_t _offset = 4;
            size_t length = readInt(_bytes, _offset);
            //cout << "length " << length << endl;
            uint8_t* bytecode = new uint8_t[length];
            memcpy(bytecode, _bytes + 8, length);

            if(verbose) {
                cout << "bytecode " << id << " " << _names[id] << _names[def] << " (" << length << ") ";
                for(uint16_t i = 0; i < length; i++) {
                    cout << to_string(bytecode[i]) << " ";
                }
                cout << endl;
            }

            _methods[_names[id] + _names[def]] = bytecode;
            method_length[_names[id] + _names[def]] = length;
        }
    }

    size_t attributes = readShort(bytes, offset);

    for(size_t i = 0; i < attributes; ++i) {
        int index = readShort(bytes, offset);
        uint8_t* blabla = readBytes(bytes, offset);

        cout << "a index " << index << endl;
        cout << "a blabla " << blabla << endl;
    }

    if(verbose)
    for(const auto& pair : method_id) {
        cout << pair.first << ": " << pair.second << "\n";
    }

    for(const auto& pair : id_method) { // Sadly all utf8 are not before nameandtype!!!
        if(pair.second.find(".") < pair.second.length()) {
            vector<string> tokens;
            stringstream check(pair.second);
            string intermediate;

            while(getline(check, intermediate, '.')) {
                tokens.push_back(intermediate);
            }

            string _name = id_method[stoi(tokens[0])] + id_method[stoi(tokens[1])];
            //cout << _name << endl;

            id_method.erase(stoi(tokens[0]));
            id_method.erase(stoi(tokens[1]));

            id_method[pair.first] = _name;
        }
        if(pair.second.find("-") < pair.second.length()) {
            string s = pair.second.substr(0, pair.second.size() - 1);
            id_method[pair.first] = _names[stoi(s)];
        }
    }

    if(verbose)
    for(const auto& pair : id_method) {
        cout << pair.first << ": " << pair.second << "\n";
    }

    uint8_t* add = _methods["yolo()V"];
    int len = method_length["yolo()V"];

    stack<int> stack;
    int local[] = {0, 0, 0, 0};
/*
    uint8_t* add = _methods["add(II)I"];
    int len = method_length["add(II)I"];

    stack<int> stack;
    int local[] = {0, 0, 0, 0};

    //s.push(45);
    //s.push(4);
    //s.push(45);

    local[0] = 45;
    local[1] = 4;
*/
cout << "stack " << stack.empty() << endl;

    machine(add, len, stack, local);

    cout << "end" << endl;
}

