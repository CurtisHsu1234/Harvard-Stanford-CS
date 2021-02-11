/**
 * File: ssmodel.cpp
 * ------------------
 * This file will contain the implementation of the SSModel class (once you
 * have finished it!
 */
 
#include "ssmodel.h"
#include "exp.h"
using namespace std;
#include "strlib.h"
#include "parser.h"

#include "ssutil.h"

double result(const Expression* exp2, Map<std::string, string> symbolTable, Set<string>& impact);
string getstring(std:: string value ,Map<std::string, string> symbolTable);

SSModel::SSModel(int nRows, int nCols, SSView *view) {
    // row: 35 col: 20
    row = nRows;
    col = nCols;
    my_ssview = view;

    function.add("average");
    function.add("sum");
    function.add("product");
    function.add("max");
    function.add("min");
    function.add("median");
    function.add("stdev");
    function.add("mean");




    string line = "A1 = SUM(A3:b16)";
    TokenScanner tmp(line);

    tmp.ignoreWhitespace();
    tmp.addWordCharacters(":");

    string s = tmp.nextToken();
    s = tmp.nextToken();
    s = tmp.nextToken();
    //my_ssview -> displayCell("A1", s);


}

SSModel::~SSModel() {}

bool SSModel::nameIsValid(const string& cellname) const {
    string cellname2 = cellname;
    cellname2[0] = toupper(cellname2[0]);

    if (cellname2.size() <= 3 && cellname2.size() >= 2) {

        if (cellname2[0] >= 65 && cellname2[0] <= 84) {
            if (cellname2.size() == 2) {
                if (cellname2[1] >= 49 && cellname2[1] <= 57) {
                    return true;
                }
            }

            if (cellname2[2] < 48 || cellname2[2] > 57) {
                return false;
            }
            if (cellname2[1] < 49 && cellname2[1] > 51) {
                return false;
            }
            if (stringToInteger(cellname2.substr(1,2)) >= 10 && stringToInteger(cellname2.substr(1,2)) <= 35) {
                return true;
            }

        }
    }

    return false;
}

bool nameValid(const string& cellname) {
    string cellname2 = cellname;
    cellname2[0] = toupper(cellname2[0]);

    if (cellname2.size() <= 3 && cellname2.size() >= 2) {

        if (cellname2[0] >= 65 && cellname2[0] <= 84) {
            if (cellname2.size() == 2) {
                if (cellname2[1] >= 49 && cellname2[1] <= 57) {
                    return true;
                }
            }

            if (cellname2[2] < 48 || cellname2[2] > 57) {
                return false;
            }
            if (cellname2[1] < 49 && cellname2[1] > 51) {
                return false;
            }
            if (stringToInteger(cellname2.substr(1,2)) >= 10 && stringToInteger(cellname2.substr(1,2)) <= 35) {
                return true;
            }

        }
    }

    return false;
}

Vector<string> range2(string s) {

    TokenScanner ter(s);
    string l = ter.nextToken();
    location loc_start;
    stringToLocation(l, loc_start);

    l = ter.nextToken();

    l = ter.nextToken();

    location loc_end;
    stringToLocation(l, loc_end);

    Vector<string> values;
    struct range ran;
    ran.startCell = loc_start;
    ran.stopCell = loc_end;

    location loc_tmp = loc_start;
    for (char c = ran.startCell.col, c2 = ran.stopCell.col; c <= c2; ++c) {

        int r = 1;
        int r2 = 35;
        if (c == ran.startCell.col || c == ran.stopCell.col) {
            if (c == ran.startCell.col) {
               r = ran.startCell.row;
            } else {
               r2 =ran.stopCell.row;
            }
        }

        if (c == ran.startCell.col && c == ran.stopCell.col) {
            r = ran.startCell.row;
            r2 =ran.stopCell.row;
        }

        for (;r <= r2; ++r) {

            loc_tmp.row = r;
            loc_tmp.col = c;

            string str = locationToString(loc_tmp);
            values.add(str);
        }
    }

    return values;
}

Vector<string> range(string s) {

    TokenScanner ter(s);
    string l = ter.nextToken();
    location loc_start;
    stringToLocation(l, loc_start);

    l = ter.nextToken();

    l = ter.nextToken();

    location loc_end;
    stringToLocation(l, loc_end);

    Vector<string> values;
    struct range ran;
    ran.startCell = loc_start;
    ran.stopCell = loc_end;

    location loc_tmp = loc_start;

        if (ran.startCell.col == ran.stopCell.col) {
            for (int r = ran.startCell.row; r <= ran.stopCell.row; ++r) {
                loc_tmp.row = r;
                loc_tmp.col = ran.startCell.col;

                string str = locationToString(loc_tmp);
                str[0]= tolower(str[0]);
                values.add(str);
            }
        } else if (ran.startCell.row == ran.stopCell.row) {
            for (char c = ran.startCell.col; c <= ran.stopCell.col; ++c) {
                loc_tmp.row = ran.startCell.row;
                loc_tmp.col = c;

                string str = locationToString(loc_tmp);
                str[0]= tolower(str[0]);

                values.add(str);
            }
        }

    return values;
}

void note(string cellname,  Map<string, Set<string>> impact_map, Map<string, string>& cellname_value, SSView*& my_ssview, Map<string, string> grammar) {
    TokenScanner tmp(grammar[cellname]);
    tmp.ignoreWhitespace();

    string tmp_cellname = tmp.nextToken();
    tmp_cellname[0] = tolower(tmp_cellname[0]);


    //grammar[tmp_cellname] = line;

    //nameIsValid(tmp_cellname);
    tmp.scanStrings();
    tmp.nextToken();
    string tm = tmp.nextToken();

    TokenScanner::TokenType ty = tmp.getTokenType(tm);
    if (ty == TokenScanner::STRING) {
        tm = tmp.getStringValue(tm);
    } else if ( ty == TokenScanner::WORD) { //function.contains(toLowerCase(tm)) &&
        TokenScanner tp(tmp.getInput());
        tp.ignoreWhitespace();
        // 4
        string look = tp.nextToken();
        look = tp.nextToken();
        look = tp.nextToken();
        look = tp.nextToken();

        tp.addWordCharacters(":");
        look = tp.nextToken();


        Vector<string> check = range(look);

//        for (int i = 0; i < check.size(); ++i) {
//            impact_map[check[i]].add(tmp_cellname);
//            //depend[tmp_cellname].add(check[i]);
//        }
        Vector<double> neww;



        for (int i = 0; i < check.size(); ++i) {
            if (stringIsDouble(getstring(check[i],cellname_value) )) {
                neww.add(stringToReal(getstring(check[i],cellname_value)));
            } else {
               neww.add(0);
            }
        }


        if (toLowerCase(tm) == "average" || toLowerCase(tm) == "mean") {
            tm = realToString(average(neww));
        } else if (toLowerCase(tm) == "sum") {
            tm = realToString(sum(neww));
        } else if (toLowerCase(tm) == "product") {
            tm = realToString(product(neww));
        } else if (toLowerCase(tm) == "max") {
            tm = realToString(max(neww));
        } else if (toLowerCase(tm) == "min") {
            tm = realToString(min(neww));
        } else if (toLowerCase(tm) == "median") {
            tm = realToString(median(neww));
        } else if (toLowerCase(tm) == "stdev") {
            tm = realToString(stdev(neww));
        }

    } else {
        TokenScanner tmp(grammar[cellname]);
        tmp.ignoreWhitespace();
        tmp.scanNumbers();
        tmp.nextToken();
        tmp.nextToken();

        const Expression* exp = parseExp(tmp);
        //parse[tmp_cellname] = exp;

        Set<string> impact;
        tm = realToString(result(exp, cellname_value, impact));

        string look = impact.toString();
//        for (string s: impact) {
//            s[0] = tolower(s[0]);
//            impact_map[s].add(tmp_cellname);
//        }
        //depend[tmp_cellname] = impact;
    }

    cellname_value[tmp_cellname] = tm;
    my_ssview -> displayCell(tmp_cellname, tm);

}

void recursion(string cellname,  Map<string, Set<string>> impact_map, Map<string, const Expression*> parse,  Map<string, string>& cellname_value, SSView*& my_ssview, Map<string, string> grammar) {
    if (cellname == "b2") {
        int i = 0;
    }



    cellname[0] = tolower(cellname[0]);
    if (impact_map[cellname].isEmpty() == false) {
        for (string s: impact_map[cellname]) {

            if (parse[s] != nullptr) {
                Set<string> impact;
                string tm = realToString(result(parse[s], cellname_value, impact));


    //            string look = impact.toString();
    //            for (string s: impact) {
    //                impact_map[s].add(tmp_cellname);
    //            }

                s[0] = tolower(s[0]);
                cellname_value[s] = tm;
                my_ssview -> displayCell(s, tm);
            } else {
                note(s, impact_map, cellname_value, my_ssview, grammar);
            }

            recursion(s, impact_map, parse, cellname_value, my_ssview, grammar);
        }
    }

    return;
}

void SSModel::setCellFromScanner(const string& cellname, TokenScanner& scanner) {

//    my_ssview -> displayCell(cellname, scanner.getStringValue(value));

//    cellname_value[cellname] = value;
//        cellname_value["g2"] = "6";
//        cellname_value["g19"] = "5";
//        cellname_value["g20"] = "5";

        string cellname2 = cellname;
        cellname2[0] = tolower(cellname2[0]);

        TokenScanner tmp = scanner;
        grammar[cellname2] = tmp.getInput().substr(4);
        tmp.ignoreWhitespace();

        string tmp_cellname = cellname2;
        nameIsValid(tmp_cellname);
        tmp.scanStrings();


        for (string s:depend[tmp_cellname]) {
            impact_map[s].remove(tmp_cellname);
        }

        //impact_map[tmp_cellname].clear();
        depend[tmp_cellname].clear();
        parse[tmp_cellname] = nullptr;

        string tm = tmp.nextToken();

        TokenScanner::TokenType ty = tmp.getTokenType(tm);
        if (ty == TokenScanner::STRING) {
            tm = tmp.getStringValue(tm);

        } else if (function.contains(toLowerCase(tm)) && ty == TokenScanner::WORD) {

            TokenScanner tp(tmp.getInput());
            tp.ignoreWhitespace();
            // 4
            string look = tp.nextToken();
            look = tp.nextToken();
            look = tp.nextToken();
            look = tp.nextToken();
            look = tp.nextToken();

            tp.addWordCharacters(":");
            look = tp.nextToken();

            Vector<string> check = range(look);
            //depend.clear();
            //impact_map.clear();
            for (int i = 0; i < check.size(); ++i) {
                impact_map[check[i]].add(tmp_cellname);
                depend[cellname2].add(check[i]);
            }

            Vector<double> neww;

            for (int i = 0; i < check.size(); ++i) {
                if (stringIsDouble(getstring(check[i],cellname_value) )) {
                    neww.add(stringToReal(getstring(check[i],cellname_value)));
                } else {
                   neww.add(0);
                }
            }

            if (toLowerCase(tm) == "average" || toLowerCase(tm) == "mean") {
                tm = realToString(average(neww));
            } else if (toLowerCase(tm) == "sum") {
                tm = realToString(sum(neww));
            } else if (toLowerCase(tm) == "product") {
                tm = realToString(product(neww));
            } else if (toLowerCase(tm) == "max") {
                tm = realToString(max(neww));
            } else if (toLowerCase(tm) == "min") {
                tm = realToString(min(neww));
            } else if (toLowerCase(tm) == "median") {
                tm = realToString(median(neww));
            } else if (toLowerCase(tm) == "stdev") {
                tm = realToString(stdev(neww));
            }

        } else {
            TokenScanner tp(tmp.getInput());
            tp.ignoreWhitespace();
            // 3
            tp.nextToken();
            tp.nextToken();
            tp.nextToken();

            tp.scanNumbers();

            const Expression* exp = parseExp(tp);
            parse[tmp_cellname] = exp;

            Set<string> impact;           
            tm = realToString(result(exp, cellname_value, impact));

            string look = impact.toString();
            //impact_map.clear();
            for (string s: impact) {
                s[0] = tolower(s[0]);
                impact_map[s].add(tmp_cellname);
            }
            //depend.clear();
            depend[tmp_cellname] = impact;
        }

        cellname_value[tmp_cellname] = tm;
        my_ssview -> displayCell(tmp_cellname, tm);

        recursion(cellname2, impact_map, parse, cellname_value, my_ssview, grammar);



}

void SSModel::printCellInformation(const string& cellname) const {
    string cellname2 = cellname;
    cellname2[0] = tolower(cellname2[0]);

    if (cellname_value.containsKey(cellname) || cellname_value.containsKey(cellname2)) {
        if (cellname_value.containsKey(cellname)) {
              cellname2 = cellname;
        }

        cout << "Cell Formula: " << grammar[cellname2] << endl;

        string str;
        for (string s: depend[cellname2]) {
            s[0] = toupper(s[0]);
            str += s;
            str += " ";
        }
        cout << "Cells that " << cellname2 << " directly depends on: " << str << endl;

        str = "";
        for (string s: impact_map[cellname2]) {
            s[0] = toupper(s[0]);
            str += s;
            str += " ";
        }
        cout << "Cells that directly depend on " << cellname2 << " : " << str << endl;
    } else {
        cout << "The cell is empty." << endl;
    }

}

void SSModel::writeToStream(ostream& outfile) const {

    for (string s: grammar) {
        if (cellname_value.containsKey(s)) {
            string L = grammar[s];
            for (int i = 0; i < L.size(); ++i) {
                outfile.put(L[i]);
            }
            outfile.put('\n');
        }
    }
}

double result(const Expression* exp2, Map<std::string, string> symbolTable, Set<string>& impact) {

    if (exp2 -> getType() == DOUBLE) {
       DoubleExp* ld = (DoubleExp*) exp2;
       return ld -> getDoubleValue();
    }
    else if (exp2 -> getType() == IDENTIFIER) {
        IdentifierExp* ld = (IdentifierExp*) exp2;
        if (nameValid(ld->getIdentifierName())) {
            impact.add(ld->getIdentifierName());
        }
        string test = ld -> get_string(ld->getIdentifierName(), symbolTable, impact);
        if (stringIsReal(test)) {
            return stringToDouble(test);
        } else {
            Expression* f = new TextStringExp(test);
            return result(f, symbolTable, impact);
        }
    }
    else if (exp2 -> getType() == COMPOUND) {
        const CompoundExp* aa = (const CompoundExp*) exp2;
        const Expression* L =  aa -> getLHS();
        const Expression* R = aa -> getRHS();

        double left = result(L, symbolTable, impact);
        double right = result(R, symbolTable, impact);

        if (aa -> getOperator() == "+") {
            return left + right;
        } else if (aa -> getOperator() == "-") {
            return left - right;
        } else if (aa -> getOperator() == "*") {
            return left * right;
        } else {
            return left / right;
        }
    }
    else {
        return 0;
    }




    return 0;
}

string getstring(std:: string value ,Map<std::string, string> symbolTable) {

    value[0] = toupper(value[0]);
    if (symbolTable.containsKey(value)) {
        return symbolTable[value];
    } else {
        value[0] = tolower(value[0]);
        if (symbolTable.containsKey(value)) {
            return symbolTable[value];
        }

        return "";
    }

    return "";
}


void SSModel::readFromStream(istream& infile) {

    string line;


    while (getline(infile, line)) {


        TokenScanner tmp(line);
        tmp.ignoreWhitespace();

        string tmp_cellname = tmp.nextToken();
        tmp_cellname[0] = tolower(tmp_cellname[0]);


        for (string s:depend[tmp_cellname]) {
            impact_map[s].remove(tmp_cellname);
        }
        //impact_map[tmp_cellname].clear();
        depend[tmp_cellname].clear();
        parse[tmp_cellname] = nullptr;

        grammar[tmp_cellname] = line;

        nameIsValid(tmp_cellname);
        tmp.scanStrings();
        tmp.nextToken();
        string tm = tmp.nextToken();

        TokenScanner::TokenType ty = tmp.getTokenType(tm);
        if (ty == TokenScanner::STRING) {
            tm = tmp.getStringValue(tm);
        } else if (function.contains(toLowerCase(tm)) && ty == TokenScanner::WORD) {
            TokenScanner tp(tmp.getInput());
            tp.ignoreWhitespace();
            // 4
            string look = tp.nextToken();
            look = tp.nextToken();
            look = tp.nextToken();
            look = tp.nextToken();

            tp.addWordCharacters(":");
            look = tp.nextToken();


            Vector<string> check = range(look);

            //impact_map.clear();
            //depend.clear();
            for (int i = 0; i < check.size(); ++i) {
                impact_map[check[i]].add(tmp_cellname);
                depend[tmp_cellname].add(check[i]);
            }
            Vector<double> neww;



            for (int i = 0; i < check.size(); ++i) {
                if (stringIsDouble(getstring(check[i],cellname_value) )) {
                    neww.add(stringToReal(getstring(check[i],cellname_value)));
                } else {
                   neww.add(0);
                }
            }


            if (toLowerCase(tm) == "average" || toLowerCase(tm) == "mean") {
                tm = realToString(average(neww));
            } else if (toLowerCase(tm) == "sum") {
                tm = realToString(sum(neww));
            } else if (toLowerCase(tm) == "product") {
                tm = realToString(product(neww));
            } else if (toLowerCase(tm) == "max") {
                tm = realToString(max(neww));
            } else if (toLowerCase(tm) == "min") {
                tm = realToString(min(neww));
            } else if (toLowerCase(tm) == "median") {
                tm = realToString(median(neww));
            } else if (toLowerCase(tm) == "stdev") {
                tm = realToString(stdev(neww));
            }

        } else {
            TokenScanner tmp(line);
            tmp.ignoreWhitespace();
            tmp.scanNumbers();
            tmp.nextToken();
            tmp.nextToken();

            const Expression* exp = parseExp(tmp);
            parse[tmp_cellname] = exp;

            Set<string> impact;
            tm = realToString(result(exp, cellname_value, impact));

            string look = impact.toString();
            //impact_map.clear();
            for (string s: impact) {
                s[0] = tolower(s[0]);
                impact_map[s].add(tmp_cellname);
            }
            //depend.clear();
            depend[tmp_cellname] = impact;
        }

        cellname_value[tmp_cellname] = tm;
        my_ssview -> displayCell(tmp_cellname, tm);       

        recursion(tmp_cellname, impact_map, parse, cellname_value, my_ssview, grammar);
    }

}

void SSModel::clear() {

    my_ssview -> displayEmptySpreadsheet();
    cellname_value.clear();

    impact_map.clear();
    parse.clear();
    depend.clear();
    grammar.clear();
}

