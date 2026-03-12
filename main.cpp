#include <iostream>
#include <cstdlib>
#include <string>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

int main() {

    string input;
    int choice;
    string level;

    cout << "===== PDF Compressor =====" << endl;

    cout << "Enter input PDF file: ";
    cin >> input;

    string output = input.substr(0, input.find(".pdf")) + "_compressed.pdf";

    cout << "\nOutput file will be: " << output << endl;

    cout << "\nChoose compression level:\n";
    cout << "1. Maximum compression (screen)\n";
    cout << "2. Balanced (ebook)\n";
    cout << "3. High quality (printer)\n";
    cout << "Enter choice: ";
    cin >> choice;

    if(choice == 1) level = "/screen";
    else if(choice == 2) level = "/ebook";
    else if(choice == 3) level = "/printer";
    else level = "/ebook";

    long original_size = fs::file_size(input);

    string command = "gs -sDEVICE=pdfwrite -dCompatibilityLevel=1.4 "
                     "-dPDFSETTINGS=" + level +
                     " -dNOPAUSE -dQUIET -dBATCH "
                     "-sOutputFile=" + output + " " + input;

    system(command.c_str());

    long compressed_size = fs::file_size(output);

    cout << "\nCompression Completed!\n";

    cout << "Original Size: " << original_size / 1024 << " KB" << endl;
    cout << "Compressed Size: " << compressed_size / 1024 << " KB" << endl;

    double reduction = ((double)(original_size - compressed_size) / original_size) * 100;

    cout << "Size Reduced: " << reduction << " %" << endl;

    return 0;
}