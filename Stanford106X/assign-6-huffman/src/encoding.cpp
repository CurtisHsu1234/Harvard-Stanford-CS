#include "encoding.h"
using namespace std;
#include "vector.h"
#include "strlib.h"
#include "string.h"
#include "filelib.h"

Map<int, int> buildFrequencyTable(istream& input) {

    Map<int, int> freqTable;
    int a = 0;
    a = input.get();
    while (a != -1) {
        if (!freqTable.containsKey(a)) {
            freqTable[a] = 1;
        } else {
            freqTable[a]++;
        }
        a = input.get();
    }

    freqTable[256] = 1;

    return freqTable;
}

HuffmanNode* recursion1(Vector<HuffmanNode*>& vec) {
    if (vec.size() < 2) {
        if (!vec.isEmpty()) {
            return vec[0];
        }
    } else {
        HuffmanNode* tmp = new HuffmanNode;
        if (vec[vec.size()-1] -> count > vec[vec.size()-2] -> count) {
            tmp -> zero = vec[vec.size()-2];
            tmp -> one = vec[vec.size()-1];
            tmp -> count = vec[vec.size()-2] -> count + vec[vec.size()-1] -> count;
            vec.remove(vec.size()-2);
            vec.remove(vec.size()-1);
            if (vec.size() != 0) {
                for (int i = vec.size()-1; i >= 0; --i) {
                    if (vec[i] -> count > tmp -> count) {
                        vec.insert(i+1, tmp);
                        break;
                    } else {
                        if (i == 0) {
                            vec.insert(0, tmp);
                        }
                    }
                }
            } else {
                vec.add(tmp);
            }
            recursion1(vec);
        } else {
            if (vec[vec.size()-1] -> count == vec[vec.size()-2] -> count) {
                if (vec[vec.size()-1] -> character < vec[vec.size()-2] -> character) {
                    tmp -> zero = vec[vec.size()-1];
                    tmp -> one = vec[vec.size()-2];
                } else {
                    tmp -> zero = vec[vec.size()-2];
                    tmp -> one = vec[vec.size()-1];
                }

                tmp -> count = vec[vec.size()-2] -> count + vec[vec.size()-1] -> count;
                vec.remove(vec.size()-2);
                vec.remove(vec.size()-1);
                if (vec.size() != 0) {
                    for (int i = vec.size()-1; i >= 0; --i) {
                        if (vec[i] -> count > tmp -> count) {
                            vec.insert(i+1, tmp);
                            break;
                        } else {
                            if (i == 0) {
                                vec.insert(0, tmp);
                            }
                        }
                    }
                } else {
                    vec.add(tmp);
                }
                recursion1(vec);
            } else {
                tmp -> zero = vec[vec.size()-1];
                tmp -> one = vec[vec.size()-2];
                tmp -> count = vec[vec.size()-2] -> count + vec[vec.size()-1] -> count;
                vec.remove(vec.size()-2);
                vec.remove(vec.size()-1);
                if (vec.size() != 0) {
                    for (int i = vec.size()-1; i >= 0; --i) {
                        if (vec[i] -> count > tmp -> count) {
                            vec.insert(i+1, tmp);
                            break;
                        } else {
                            if (i == 0) {
                                vec.insert(0, tmp);
                            }
                        }
                    }
                } else {
                    vec.add(tmp);
                }
                recursion1(vec);
            }
        }
    }

    return vec[0];
}

HuffmanNode* buildEncodingTree(const Map<int, int>& freqTable) {
    Map<int, int> freqTable2 = freqTable;
    Vector<HuffmanNode*> vec;
    do {
        int big = 0;
        int key2;
        for (int key: freqTable2) {
            if (big == 0) {
                big = freqTable2[key];
                key2 = key;
            }

            if (freqTable2[key] > big) {
                big = freqTable2[key];
                key2 = key;
            }
        }
        HuffmanNode* node = new HuffmanNode;
        node -> character = key2;
        node -> count = big;
        node -> zero = nullptr;
        node -> one = nullptr;
        vec.add(node);

        freqTable2.remove(key2);
    } while (!freqTable2.isEmpty());

    HuffmanNode* tmp = recursion1(vec);

    return tmp;
}

void recursion2(HuffmanNode* encodingTree, Map<int, string>& encodingMap, string s) {
    string tm;

    if (s != "" && encodingTree -> character != 257) {
        encodingMap[(int)encodingTree -> character] = s;
    }

    HuffmanNode* tmp = encodingTree -> zero;
    tm = "0";
    s += tm;
    if (tmp != nullptr) {
        recursion2(tmp, encodingMap, s);
    }
    s .erase(s.size()-1);

    tm = "1";
    s += tm;
    tmp = encodingTree -> one;
    if (tmp != nullptr) {
        recursion2(tmp, encodingMap, s);
    }
}

Map<int, string> buildEncodingMap(HuffmanNode* encodingTree) {  
    Map<int, string> encodingMap;
    string s;
    recursion2(encodingTree, encodingMap, s);

    return encodingMap;
}

void encodeData(istream& input, const Map<int, string>& encodingMap, obitstream& output) {
    int k = 0;
    char s = input.get();
    while (s != -1) {
        for (int i = 0; i < encodingMap[s].length(); ++i) {
            k = charToInteger(encodingMap[s][i]);
            output.writeBit(k);
        }
        k = 0;
        s = input.get();
    }

    for (int i = 0; i < encodingMap[256].length(); ++i) {
        k = charToInteger(encodingMap[256][i]);
        output.writeBit(k);
    }

    return;
}

void decodeData(ibitstream& input, HuffmanNode* encodingTree, ostream& output) {
    int k = input.readBit();
    string s;
    HuffmanNode* tmp = encodingTree;
    int count = 0;

    while (k != -1) {
        if (k == 0) {
            tmp = tmp -> zero;
            if (tmp -> character != 257) {
                s += tmp -> character;
                ++count;
                if (tmp -> character == 256) {
                    break;
                }
                tmp = encodingTree;
            }

        } else {
            tmp = tmp -> one;
            if (tmp -> character != 257) {
                s += tmp -> character;
                ++count;
                if (tmp -> character == 256) {
                    break;
                }
                tmp = encodingTree;
            }

        }
        k = input.readBit();
    }

    const char* ss = s.c_str();
    output.write(ss, count-1);

}

void encodeData2(istream& input, const Map<int, string>& encodingMap, obitstream& output, Map<int, int> freqTable) {
    output << freqTable;

    int k = 0;
    char s = input.get();
    while (s != -1) {
        for (int i = 0; i < encodingMap[s].length(); ++i) {
            k = charToInteger(encodingMap[s][i]);
            output.writeBit(k);
        }
        k = 0;
        s = input.get();
    }

    for (int i = 0; i < encodingMap[256].length(); ++i) {
        k = charToInteger(encodingMap[256][i]);
        output.writeBit(k);
    }

    return;
}

void compress(istream& input, obitstream& output) {
    Map<int, int> freqTable = buildFrequencyTable(input);

    const Map<int, string> encodingMap = buildEncodingMap(buildEncodingTree(freqTable));
    rewindStream(input);
    encodeData2(input, encodingMap, output, freqTable);
}

void decompress(ibitstream& input, ostream& output) {
    Map<int, int> freqTable;
    input >> freqTable;
    HuffmanNode* encodingTree = buildEncodingTree(freqTable);
    decodeData(input, encodingTree, output);
}

void del(HuffmanNode* node, int& count) {
    HuffmanNode* tmp = node -> zero;
    if (tmp != nullptr) {
        del(tmp, count);
    }

    tmp = node -> one;
    if (tmp != nullptr) {
        del(tmp, count);
    }

    ++count;
    delete node;
    node = nullptr;
}

void freeTree(HuffmanNode* node) {
    int count = 0;
    if (node != nullptr) {
        del(node, count);
        cout << "count: " << count << endl;
    }
}
