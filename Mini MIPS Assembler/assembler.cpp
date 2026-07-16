#include <bits/stdc++.h>
#include <sstream>
#include <string>

using namespace std;

void BinarytoHex(string binnum,ofstream &out)
{
    char hexa[1000];
    string app="";
    int temp;
    long int i=0,j=0;

    while(binnum[i]){
        binnum[i] = binnum[i] -48;
        ++i;
    }
    --i;
    while(i-2>=0){
        temp =  binnum[i-3] *8 + binnum[i-2] *4 +  binnum[i-1] *2 + binnum[i] ;
        if(temp > 9)
            hexa[j++] = temp + 55;
        else
            hexa[j++] = temp + 48;
        i=i-4;
    }
    if(i ==1)
        hexa[j] = binnum[i-1] *2 + binnum[i] + 48 ;
    else if(i==0)
        hexa[j] =  binnum[i] + 48 ;
    else
        --j;

    while(j>=0){
        app += hexa[j--];
    }
    out<<app<<endl;
}


string decimalToBinary(int n, int digits) {
    string binary = bitset<8>(n).to_string(); // Change 8 to the desired number of digits
    return binary.substr(8 - digits); // Extracting required number of digits
}

int main() {
    string binary;
    ifstream input("input.txt");
    ofstream output("output_binary.txt");
    ofstream output2("output_hexa.txt");

    string op, rs, rt, rd, j, cons;
    string instruction, fil;

    output2 << "v2.0 raw" << endl;

    string R[2][10] = {
        {"add", "sub", "and", "or", "addi", "lw", "sw", "beq", "jump"},
        {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111", "1000"}
    };

    string registers[2][4] = {
        {"$t0", "$t1", "$s0", "$s1"},
        {"00", "01", "10", "11"}
    };

    int temp = 1;
    string rsn, rtn, rdn; // Initialize register strings

    while (input >> instruction) {
        int i;
        for (i = 0; i < 9; i++) {
            if (instruction == R[0][i]) {
                op = R[1][i];
                break;
            }
        }
        if (i == 10) {
            cout << "Instruction not found!" << endl;
            continue;
        }

        if (op == "0000" || op == "0001" || op == "0010" || op == "0011") { // add, sub, and, or
            string rs, rd, rt;

            input >> rd >> rs >> rt;

            //rd.erase(rd.begin() + rd.length() - 1, rd.end());
            //rs.erase(rs.begin() + rs.length() - 1, rs.end());

            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (count == 3) {
                    break;
                }
                if (rd == registers[0][i]) {
                    rdn = registers[1][i];

                    if (rdn == "000") {
                        cout << "Zero register can't be used" << endl;
                        temp = 0;
                        break;
                    }
                    count++;
                }
                if (rs == registers[0][i]) {
                    rsn = registers[1][i];
                    count++;
                }
                if (rt == registers[0][i]) {
                    rtn = registers[1][i];
                    count++;
                }
            }

            if (temp) {
                binary = op + rsn + rtn + rdn;
                BinarytoHex(binary, output2);
                output << op << rsn << rtn << rdn << endl;
            } else {
                output << endl;
            }
            temp = 1;
        }

        else if (op == "0100") // addi
        {
            int imm; // Immediate value
            input >> rt >> rs >> imm; // Read immediate value
            rt.erase(rt.begin() + rt.length() - 1, rt.end());
            rs.erase(rs.begin() + rs.length() - 1, rs.end());

            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (count == 3) {
                    break;
                }
                if (rt == registers[0][i]) {
                    rtn = registers[1][i];
                    if (rtn == "00" && op == "0000") { // Zero can't be used for rt
                        cout << "Zero can't be used" << endl;
                        temp = 0;
                        break;
                    }
                    count++;
                }
                if (rs == registers[0][i]) {
                    rsn = registers[1][i];
                    if (rsn == "00" && op == "0101") { // Zero can't be used for rs
                        cout << "Zero can't be used" << endl;
                        temp = 0;
                        break;
                    }
                    count++;
                }
            }

            if (temp) {
                string immBin = decimalToBinary(imm, 2); // Convert immediate value to binary (assuming 2 bits)
                output << op << rsn << rtn << immBin << endl;
                binary = op + rsn + rtn + immBin;
                BinarytoHex(binary, output2);
            } else {
                output << endl;
            }

            temp = 1;
        }

        else if (op == "0111") // beq
        {
            int offset; // Offset value
            input >> rs >> rt >> offset; // Read offset value
            rt.erase(rt.begin() + rt.length() - 1, rt.end());
            rs.erase(rs.begin() + rs.length() - 1, rs.end());

            if (offset < 0 || offset > 3) { // Check for valid offset range
                cout << "Invalid Offset!" << endl;
                output << endl;
                continue;
            }

            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (count == 2) {
                    break;
                }
                if (rt == registers[0][i]) {
                    rtn = registers[1][i];
                    count++;
                }
                if (rs == registers[0][i]) {
                    rsn = registers[1][i];
                    count++;
                }
            }

            string offsetBin = decimalToBinary(offset, 2); // Convert offset value to binary (assuming 2 bits)
            output << op << rsn << rtn << offsetBin << endl;
            binary = op + rsn + rtn + offsetBin;
            BinarytoHex(binary, output2);

            temp = 1;
        }

        else if (op == "0101" || op == "0110") { // lw, sw
            string rdin, rsin;
            string immediate, source;
            input >> rdin >> source;

            // Extracting source register
            for (int i = 0; i < source.length(); i++) {
                if (source[i] == '$') {
                    rsin = rsin + source[i] + source[i + 1] + source[i + 2];
                    break;
                }
            }

            // Extracting immediate value
            for (int i = 0; i < source.length(); i++) {
                if (source[i] == '(')
                    break;
                immediate = immediate + source[i];
            }

            rdin.erase(rdin.begin() + rdin.length() - 1, rdin.end());
            int value = atoi(immediate.c_str());

            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (count == 3) {
                    break;
                }
                if (rdin == registers[0][i]) {
                    rdn = registers[1][i];
                    if (rdn == "00") {
                        cout << "Zero register can't be used" << endl;
                        temp = 0;
                        break;
                    }
                    count++;
                }
                if (rsin == registers[0][i]) {
                    rsn = registers[1][i];
                    count++;
                }
            }

            if (value >= 0 && value < 3 && value % 2 == 0) {
                string shbin = decimalToBinary(value, 2); // Assuming 2 bits for immediate value

                immediate = shbin;

                if (temp) {
                    output << op << rsn << rdn << immediate << endl;
                    binary = op + rsn + rdn + immediate;
                    BinarytoHex(binary, output2);
                } else {
                    output << endl;
                }
            } else {
                cout << "Invalid Offset!" << endl;
                output << endl;
            }

            temp = 1;
            registers[0][0] = "$zero";
        }

        else if (op == "1000") // jump
        {
            int target; // Target address
            input >> target; // Read target address

            if (target < 0 || target > 3) { // Check for valid target address range
                cout << "Invalid Target Address!" << endl;
                output << endl;
                continue;
            }

            string targetBin = decimalToBinary(target, 2); // Convert target address to binary (assuming 2 bits)
            output << op << "00" << "00" << targetBin << endl; // Since rs and rt are not used, they are set to "00"
            binary = op + "00" + "00" + targetBin;
            BinarytoHex(binary, output2);

            temp = 1;
        }
    }

    cout << "Successfully converted to binary as well as hexadecimal" << endl;

    return 0;
}
