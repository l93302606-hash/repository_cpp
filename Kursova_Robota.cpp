#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
using namespace std;

bool compress_file(const string& in_path, const string& out_path) {
    ifstream in(in_path, ios::binary);
    if (!in) return false;

    ofstream out(out_path, ios::binary);
    if (!out) return false;

    int current = -1;
    int count = 0;

    while (true) {
        int c = in.get();
        if (c == EOF) break;

        if (current == -1) {
            current = c;
            count = 1;
        } else if (c == current && count < 255) {
            count++;
        } else {
            out.put((unsigned char)count);
            out.put((unsigned char)current);
            current = c;
            count = 1;
        }
    }

    if (current != -1) {
        out.put((unsigned char)count);
        out.put((unsigned char)current);
    }

    return true;
}

bool decompress_file(const string& in_path, const string& out_path) {
    ifstream in(in_path, ios::binary);
    if (!in) return false;

    ofstream out(out_path, ios::binary);
    if (!out) return false;

    while (true) {
        int count = in.get();
        if (count == EOF) break;

        int value = in.get();
        if (value == EOF) return false;

        for (int i = 0; i < count; ++i)
            out.put((unsigned char)value);
    }

    return true;
}

void print_help(const char* prog) {
    cout << "Usage:\n";
    cout << "  " << prog << " -c input output\n";
    cout << "  " << prog << " -d input output\n";
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        print_help(argv[0]);
        return 1;
    }

    string mode = argv[1];
    string in_path = argv[2];
    string out_path = argv[3];

    bool ok = false;

    if (mode == "-c") {
        ok = compress_file(in_path, out_path);
    } else if (mode == "-d") {
        ok = decompress_file(in_path, out_path);
    } else {
        print_help(argv[0]);
        return 1;
    }

    return ok ? 0 : 1;
}
