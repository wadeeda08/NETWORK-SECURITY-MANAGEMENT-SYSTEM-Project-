// libraries: input/output (cin, cout)
#include <iostream>
// library for the string class (text handling)
#include <string>
// library for string streams (used to turn numbers into text)
#include <sstream>
// library for vector (a resizable array)
#include <vector>
// library for ready-made algorithms such as sort and swap
#include <algorithm>
// library for system() and other general functions
#include <cstdlib>
// library that gives INT_MAX (the biggest int value)
#include <climits>
// the next lines are used only when the program is compiled on Windows
#ifdef _WIN32
// Windows library for console colours, Sleep and screen size
#include <windows.h>
#endif
// lets us write cout and string instead of std::cout and std::string
using namespace std;
// maximum devices in the network (the arrays are made this big)
const int MAX_DEVICES = 20;       // maximum devices in the network
// maximum links that can be remembered when a device is deleted (needed for undo)
const int MAX_SAVED_LINKS = 40;   // links saved when a device is deleted (for undo)
// maximum actions that the undo deque and the redo deque can hold
const int DEQ_CAP = 30;           // size of the undo / redo deques
// INF means "infinity" (a distance that is not reached yet); it is the biggest int value
const int INF = INT_MAX;
// number of characters in the title lines and the separator lines
const int SCREEN_W = 64;          // width of titles and separators
// ---- CONSOLE COLORS (Windows color codes; ANSI codes on other systems) ----
//  Scheme: cyan = headings, green = success, red = warning/error,
//  yellow = important information, white = normal text
// normal light grey text
const int COL_DEFAULT = 7;
// dark grey text (used for hints)
const int COL_GREY = 8;
// bright blue text
const int COL_BLUE = 9;
// bright green text (success)
const int COL_GREEN = 10;
// bright cyan text (headings)
const int COL_CYAN = 11;
// bright red text (errors and warnings)
const int COL_RED = 12;
// magenta text
const int COL_MAGENTA = 13;
// bright yellow text (important information)
const int COL_YELLOW = 14;
// bright white text
const int COL_WHITE = 15;
// Theme "CYAN PULSE" (first screen + main menu): cyan = main accent, steel blue = second accent,
// deep blue = heading bars, white = text, grey = hints, red = exit / warnings only.
// number of the steel blue colour
const int COL_STEEL = 3;                // steel blue
// number of the light grey colour
const int COL_SILVER = 7;               // light grey (neutral bars)
// number of the deep blue colour
const int COL_DEEP = 1;                 // deep blue
// Function to change the text color
// sets the colour of the text that is printed after this line
inline void setColor(int c) {
// Windows version: ask the console to use colour number c
#ifdef _WIN32
    // get the console handle, then apply the colour (WORD is the number type Windows uses)
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)c);
// other systems (Linux/Mac): use ANSI escape codes instead
#else
    // code holds the ANSI colour text; "0" means normal colour
    const char* code = "0";
    // choose the ANSI code that matches the colour number
    switch (c) {
        // grey
        case COL_GREY:    code = "1;30"; break;
        // blue
        case COL_BLUE:    code = "1;34"; break;
        // green
        case COL_GREEN:   code = "1;32"; break;
        // cyan
        case COL_CYAN:    code = "1;36"; break;
        // red
        case COL_RED:     code = "1;31"; break;
        // magenta
        case COL_MAGENTA: code = "1;35"; break;
        // yellow
        case COL_YELLOW:  code = "1;33"; break;
        // white
        case COL_WHITE:   code = "1;37"; break;
        // steel blue
        case COL_STEEL:   code = "36";   break;
        // deep blue
        case COL_DEEP:    code = "34";   break;
        // any other colour number gives the normal colour
        default:          code = "0";    break;
    }
    // print the escape code, which changes the colour in the terminal
    cout << "\033[" << code << "m";
#endif
}
// Function to clear the screen
// clears the whole console screen
inline void clearScreen() {
#ifdef _WIN32
    // Windows: "cls" is the clear screen command
    int r = system("cls");
#else
    // Linux/Mac: "clear" is the clear screen command
    int r = system("clear");
#endif
    // r is not used; this line only stops the compiler warning about an unused value
    (void)r;
}
// Function to find the width of the console window (used to center the screens)
// returns how many characters fit in one line of the console window
inline int getConsoleWidth() {
#ifdef _WIN32
    // info will hold the console details (size, position, and so on)
    CONSOLE_SCREEN_BUFFER_INFO info;
    // if the details are read successfully, work out the width
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
        // width = right edge - left edge + 1
        return info.srWindow.Right - info.srWindow.Left + 1;
#endif
    // default width when the real width is not known
    return 80;
}
// Function to find the height of the console window (used to center the welcome screen)
// returns how many lines fit in the console window
inline int getConsoleHeight() {
#ifdef _WIN32
    // info will hold the console details
    CONSOLE_SCREEN_BUFFER_INFO info;
    // if the details are read successfully, work out the height
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
        // height = bottom edge - top edge + 1
        return info.srWindow.Bottom - info.srWindow.Top + 1;
#endif
    // default height when the real height is not known
    return 30;
}
// Function to wait a few milliseconds (used for the loading bar)
// waits for 'ms' milliseconds
inline void delayMs(int ms) {
#ifdef _WIN32
    // Windows: pause the program for ms milliseconds
    Sleep(ms);
#else
    // other systems: no waiting, ms is marked as unused
    (void)ms;
#endif
}
// risk score colors: red = high, yellow = medium, green = low
// gives a colour for a risk score
inline int riskColor(int risk) {
    // risk 8 or more is high risk, so red
    if (risk >= 8) return COL_RED;
    // risk 5 to 7 is medium risk, so yellow
    if (risk >= 5) return COL_YELLOW;
    // risk below 5 is low risk, so green
    return COL_GREEN;
}
// link difficulty colors: a LOW difficulty is easy for the attacker (dangerous)
// gives a colour for the difficulty of a link
inline int costColor(int cost) {
    // difficulty 1 to 3 is easy for the attacker, so red
    if (cost <= 3) return COL_RED;
    // difficulty 4 to 6 is medium, so yellow
    if (cost <= 6) return COL_YELLOW;
    // difficulty above 6 is hard for the attacker, so green
    return COL_GREEN;
}
// ---- SMALL STRING HELPERS ----
// turns an integer into text (for example 5 becomes "5")
inline string itos(int v) {
    // o is a stream that works like cout but keeps the text in memory
    ostringstream o;
    // write the number into the stream
    o << v;
    // give back the text that is stored in the stream
    return o.str();
}
// removes the spaces, tabs and new lines from the start and the end of a text
inline string trim(const string& s) {
    // a = first position, b = position after the last character
    size_t a = 0, b = s.size();
    // move a forward while the character at a is a space, tab or new line
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    // move b backward while the character before b is a space, tab or new line
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
    // return only the part between a and b
    return s.substr(a, b - a);
}
// makes a copy of the text in small letters
inline string toLower(string s) {
    // check every character one by one
    for (size_t i = 0; i < s.size(); i++)
        // if the character is a capital letter, change it to the small letter
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = (char)(s[i] - 'A' + 'a');
    // give back the changed copy
    return s;
}
// makes a copy of the text in capital letters
inline string toUpper(string s) {
    // check every character one by one
    for (size_t i = 0; i < s.size(); i++)
        // if the character is a small letter, change it to the capital letter
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = (char)(s[i] - 'a' + 'A');
    // give back the changed copy
    return s;
}
// adds spaces on the right side until the text is w characters long
inline string padRight(const string& s, int w) {
    // r is a copy of the text
    string r = s;
    // keep adding one space at the end until the length is w
    while ((int)r.size() < w) r += ' ';
    // give back the padded text
    return r;
}
// adds spaces on the left side until the text is w characters long
inline string padLeft(const string& s, int w) {
    // r is a copy of the text
    string r = s;
    // keep adding one space at the start until the length is w
    while ((int)r.size() < w) r = " " + r;
    // give back the padded text
    return r;
}
// cut a long text so that it fits in a table column
inline string fitText(const string& s, int w) {
    // if the text already fits, give it back as it is
    if ((int)s.size() <= w) return s;
    // if the column is very small, simply cut the text
    if (w <= 2) return s.substr(0, w);
    // otherwise cut the text and put ".." at the end to show that it was shortened
    return s.substr(0, w - 2) + "..";
}
// ---- SCREEN HELPERS : titles, headings, messages, menus ----
// prints the character ch, n times in the same line
inline void printRepeat(char ch, int n) {
    // repeat the printing n times
    for (int i = 0; i < n; i++) cout << ch;
}
// Function to print a centered title between two lines of "="
// color is the colour of the title lines
inline void printTitle(const string& title, int color) {
    // set the title colour
    setColor(color);
    // print the top line of "="
    printRepeat('=', SCREEN_W);
    // go to the next line
    cout << "\n";
    // pad = spaces needed on the left side to put the title in the centre
    int pad = (SCREEN_W - (int)title.size()) / 2;
    // if the title is longer than the line, do not use a negative number
    if (pad < 0) pad = 0;
    // print the spaces
    printRepeat(' ', pad);
    // print the title and go to the next line
    cout << title << "\n";
    // print the bottom line of "="
    printRepeat('=', SCREEN_W);
    // go to the next line
    cout << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// heading of an operation, for example: [ ADD NEW DEVICE ]
// prints a heading in capital letters inside [ ]
inline void printSub(const string& text) {
    // cyan colour for the heading
    setColor(COL_CYAN);
    // new line, then [ HEADING ] in capital letters, then a blank line
    cout << "\n[ " << toUpper(text) << " ]\n\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// status label such as [ DEVICE REGISTERED ]
// prints a status label such as [ SUCCESS ] in the given colour
inline void printTag(const string& tag, int color) {
    // set the colour of the label
    setColor(color);
    // print the label inside [ ]
    cout << "[ " << tag << " ] ";
    // back to normal colour for the message that follows
    setColor(COL_DEFAULT);
}
// prints a green SUCCESS message
inline void msgOk(const string& s) {
    // green label
    printTag("SUCCESS", COL_GREEN);
    // the message text
    cout << s << "\n";
}
// prints a red ERROR message
inline void msgErr(const string& s) {
    // red label
    printTag("ERROR", COL_RED);
    // the message text
    cout << s << "\n";
}
// prints a cyan INFO message
inline void msgInfo(const string& s) {
    // cyan label
    printTag("INFO", COL_CYAN);
    // the message text
    cout << s << "\n";
}
// prints a yellow WARNING message
inline void msgWarn(const string& s) {
    // yellow label
    printTag("WARNING", COL_YELLOW);
    // the message text
    cout << s << "\n";
}
// prints one menu line such as   [1]  Add device
inline void menuItem(const string& key, const string& text) {
    // two spaces at the start of the line
    cout << "  ";
    // yellow colour for the key
    setColor(COL_YELLOW);
    // print the key inside [ ] and fill it up to 6 characters so the texts line up
    cout << padRight("[" + key + "]", 6);
    // white colour for the menu text
    setColor(COL_WHITE);
    // print the menu text
    cout << text << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// a "Label : value" line with the value in a color
// prints a line like  Name  : value  with the value in the given colour
inline void printField(const string& label, const string& value, int color) {
    // the label is padded to 18 characters so the colons line up
    cout << "  " << padRight(label, 18) << ": ";
    // set the colour of the value
    setColor(color);
    // print the value
    cout << value << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// ---- COLOUR "CHIPS": dark text on a bright coloured background. ----
//  Used for the menu keys and for the heading bars (they really pop).
//  Works with the colours COL_GREEN, COL_CYAN, COL_RED, COL_MAGENTA,
//  COL_YELLOW and COL_WHITE.
// chip colour c: dark text on a bright background of colour c
void setChip(int c) {
#ifdef _WIN32
    // Windows: the background colour is stored in the upper 4 bits, so c is shifted left by 4
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)(c << 4));
#else
    // other systems: set the colour first
    setColor(c);
    // reverse video swaps text and background colours
    cout << "\033[7m";      // reverse video: the colour becomes the background
#endif
}
// Bar with its own text colour: background bg, text fg (e.g. white text on a blue bar)
// bar with background colour bg and text colour fg
void setBar(int bg, int fg) {
#ifdef _WIN32
    // Windows: combine the background (shifted left by 4) and the text colour in one number
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)((bg << 4) | fg));
#else
    // b holds the ANSI code of the background colour ("100" = default grey)
    const char* b = "100";
    // choose the ANSI background code that matches bg
    switch (bg) {
        // deep blue
        case COL_DEEP: b = "44"; break;
        // steel blue
        case COL_STEEL: b = "46"; break;
        // silver
        case COL_SILVER: b = "47"; break;
        // blue
        case COL_BLUE: b = "104"; break;
        // green
        case COL_GREEN: b = "102"; break;
        // cyan
        case COL_CYAN: b = "106"; break;
        // red
        case COL_RED: b = "101"; break;
        // magenta
        case COL_MAGENTA: b = "105"; break;
        // yellow
        case COL_YELLOW: b = "103"; break;
        // white
        case COL_WHITE: b = "107"; break;
    }
    // print the background code and the text code (white, cyan or dark text)
    cout << "\033[" << b << ";" << (fg == COL_WHITE ? "97" : (fg == COL_CYAN ? "96" : "30")) << "m";
#endif
}
// ---- STEP TRACE HELPERS (DFS, Dijkstra, BFS and BST search show their steps in this style) ----
// turns a step number into 2 digits (3 becomes "03")
inline string stepNo(int n) {
    // convert the number to text
    string s = itos(n);
    // if it is a single digit, put a 0 in front
    if (n < 10) s = "0" + s;
    // give back the text
    return s;
}
// header of one step:   [03]  POP    WebSrv          shortest distance = 5
// prints the first line of a step: step number, a coloured action label, the device name and some information
inline void stepHeader(int n, const string& action, int color, const string& name, const string& info) {
    // two spaces at the start of the line
    cout << "  ";
    // grey colour for the step number
    setColor(COL_GREY);
    // print the step number inside [ ]
    cout << "[" << stepNo(n) << "] ";
    // coloured chip for the action word (PUSH, POP, and so on)
    setChip(color);
    // print the action word and fill it up to 7 characters so the lines align
    cout << " " << padRight(action, 7) << " ";
    // back to normal colour
    setColor(COL_DEFAULT);
    // a space after the chip
    cout << " ";
    // white colour for the device name
    setColor(COL_WHITE);
    // print the device name and fill it up to 16 characters
    cout << padRight(name, 16);
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the extra information and go to the next line
    cout << info << "\n";
}
// detail line of a step:        Stack    : Firewall -> WebSrv
// prints one detail line of a step (label : value)
inline void stepField(const string& label, const string& value, int color = COL_DEFAULT) {
    // seven spaces so the detail lines sit under the step line
    cout << "       ";
    // cyan colour for the label
    setColor(COL_CYAN);
    // print the label and fill it up to 10 characters
    cout << padRight(label, 10);
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the colon
    cout << ": ";
    // set the colour of the value
    setColor(color);
    // print the value and go to the next line
    cout << value << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// highlighted result line of a step (for example: ATTACK PATH 1 FOUND)
// prints a highlighted line with a result of a step
inline void stepBanner(const string& text, int color) {
    // seven spaces so it lines up with the other detail lines
    cout << "       ";
    // coloured background for the banner
    setChip(color);
    // print the text with one space on each side
    cout << " " << text << " ";
    // back to normal colour
    setColor(COL_DEFAULT);
    // go to the next line
    cout << "\n";
}
// ---- TABLES (bordered tables used on every screen) ----
// one table row: up to 8 cells, each with its own color
// one row of a table; every row has up to 8 cells
struct Row {
    // text of every cell
    string cell[8];
    // colour of every cell
    int color[8];
    // n = how many cells are filled now
    int n;
    // constructor: a new row starts with 0 cells
    Row() : n(0) {}
    // add: puts a new cell at the end of the row (the colour is optional)
    Row& add(const string& text, int c = COL_DEFAULT) {
        // store the text of the cell
        cell[n] = text;
        // store the colour of the cell
        color[n] = c;
        // the row has one more cell now
        n++;
        // give back the row itself, so calls can be chained: row.add("a").add("b")
        return *this;
    }
};
// Function to print a horizontal border line:  +------+------+
// prints a border line like +------+------+ (w[] = width of each column, n = number of columns)
inline void tableLine(const int w[], int n) {
    // cyan colour for the border
    setColor(COL_CYAN);
    // first corner
    cout << "+";
    // go through every column
    for (int i = 0; i < n; i++) {
        // print dashes; the column width + 2 (one space on each side)
        printRepeat('-', w[i] + 2);
        // print the corner after the column
        cout << "+";
    }
    // go to the next line
    cout << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// Function to print one table row
// prints one row of the table with the | borders
inline void tableRow(const Row& r, const int w[]) {
    // cyan colour for the border
    setColor(COL_CYAN);
    // left border of the table
    cout << "|";
    // go through every cell of the row
    for (int i = 0; i < r.n; i++) {
        // set the colour of this cell
        setColor(r.color[i]);
        // cut the text if it is too long, fill it with spaces to the column width, and put a space on each side
        cout << " " << padRight(fitText(r.cell[i], w[i]), w[i]) << " ";
        // cyan colour for the border
        setColor(COL_CYAN);
        // border after the cell
        cout << "|";
    }
    // go to the next line
    cout << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// Function to print the heading of a table (border, column names, border)
// prints the heading of a table: border, column names, border
inline void tableHeader(const Row& r, const int w[]) {
    // h is a copy of the row, so the original colours stay the same
    Row h = r;
    // make all the column names cyan
    for (int i = 0; i < h.n; i++) h.color[i] = COL_CYAN;
    // top border
    tableLine(w, h.n);
    // the row with the column names
    tableRow(h, w);
    // bottom border
    tableLine(w, h.n);
}
// ---- INPUT HELPERS (everything uses getline so input never gets stuck) ----
// shows the prompt, reads one whole line from the keyboard and returns it without extra spaces
inline string readLine(const string& prompt) {
    // white colour for the prompt
    setColor(COL_WHITE);
    // print the prompt text
    cout << prompt;
    // back to normal colour for the typing
    setColor(COL_DEFAULT);
    // s will hold what the user types
    string s;
    // read the whole line; if reading fails (the input has ended), close the program
    if (!getline(cin, s)) {
        // print a new line
        cout << "\n";
        // stop the program
        exit(0);
    }
    // return the line after removing the spaces at the start and at the end
    return trim(s);
}
inline bool parseInt(const string& s, int& out) {
    // an empty text or a very long text cannot be a valid number
    if (s.empty() || s.size() > 6) return false;
    // i = position of the character that is checked now
    size_t i = 0;
    // neg becomes true when the number has a minus sign
    bool neg = false;
    // if the first character is a minus sign
    if (s[0] == '-') {
        // remember that the number is negative
        neg = true;
        // start checking from the second character
        i = 1;
        // a lone "-" is not a number
        if (s.size() == 1) return false;
    }
    // v builds the number step by step
    int v = 0;
    // go through the characters one by one
    for (; i < s.size(); i++) {
        // if a character is not a digit, the text is not a number
        if (s[i] < '0' || s[i] > '9') return false;
        // add the new digit at the end of the number (for example 12 and digit 3 gives 123)
        v = v * 10 + (s[i] - '0');
    }
    // use the minus sign if it was there
    out = neg ? -v : v;
    // the text was a valid number
    return true;
}
// Function to read a whole number inside a range (asks again if the input is wrong)
// asks for a whole number between lo and hi, and asks again until the input is correct
inline int readInt(const string& prompt, int lo, int hi) {
    // repeat until a valid number is entered
    while (true) {
        // read the text that the user typed
        string s = readLine(prompt);
        // v will hold the number
        int v = 0;
        // if the text is a number and it is inside the range, return it
        if (parseInt(s, v) && v >= lo && v <= hi) return v;
        // otherwise show a red warning
        printTag("WARNING: INVALID INPUT", COL_RED);
        // tell the user which numbers are allowed
        cout << "Please enter a number from " << lo << " to " << hi << ".\n";
    }
}
// asks a yes/no question and returns true for yes and false for no
inline bool readYesNo(const string& prompt) {
    // repeat until y or n is entered
    while (true) {
        // read the answer and change it to small letters
        string s = toLower(readLine(prompt));
        // y or yes means true
        if (s == "y" || s == "yes") return true;
        // n or no means false
        if (s == "n" || s == "no") return false;
        // otherwise show a red warning
        printTag("WARNING: INVALID INPUT", COL_RED);
        // tell the user what to type
        cout << "Please type y or n.\n";
    }
}
// waits until the user presses Enter
inline void pauseScreen() {
    // grey colour for the hint
    setColor(COL_GREY);
    // print the hint text
    cout << "\n  Press Enter to continue...";
    // back to normal colour
    setColor(COL_DEFAULT);
    // s only receives the Enter key; the text is not used
    string s;
    // if the input has ended, close the program
    if (!getline(cin, s)) exit(0);
}
// ---- IP ADDRESS HELPER: "10.0.1.20" -> number (used as the BST key) ----
// checks an IP address such as 10.0.1.20 and turns it into one number (key); returns false for a wrong address
inline bool parseIP(const string& ip, unsigned long& key) {
    // parts = how many numbers were found, digits = how many digits the current number has
    int parts = 0, digits = 0;
    // val is the value of the current part
    long val = 0;
    // start the key from 0
    key = 0;
    // go through every character; one extra round with '.' at the end closes the last part
    for (size_t i = 0; i <= ip.size(); i++) {
        // c is the current character (the end of the text is treated like a dot)
        char c = (i < ip.size()) ? ip[i] : '.';
        // if the character is a digit
        if (c >= '0' && c <= '9') {
            // add the digit to the current part
            val = val * 10 + (c - '0');
            // count the digit
            digits++;
            // a part cannot be bigger than 255 and cannot have more than 3 digits
            if (val > 255 || digits > 3) return false;
        // if the character is a dot, one part is finished
        } else if (c == '.') {
            // two dots together (or a dot at the start) is wrong
            if (digits == 0) return false;
            // every part is one "base 256" digit, so the whole IP becomes one number
            key = key * 256 + (unsigned long)val;
            // one more part is finished
            parts++;
            // start the next part from 0
            val = 0;
            // start counting the digits again
            digits = 0;
            // more than 4 parts is wrong
            if (parts > 4) return false;
        // any other character is wrong
        } else {
            // wrong address
            return false;
        }
    }
    // the address is correct only when it has exactly 4 parts
    return parts == 4;
}
// ---- SHARED DATA TYPES: device data, undo/redo actions, and the deque ----
// the data of one device (used to save a device before and after a change)
struct DevData {
    // name of the device
    string name;
    // IP address of the device
    string ip;
    // type of the device (Server, Router, and so on)
    string type;
    // risk score of the device
    int risk;
    // constructor: the risk starts from 0
    DevData() : risk(0) {}
};
// the kinds of actions that can be undone or redone
enum ActionKind { ACT_ADD_DEV = 1, ACT_DEL_DEV, ACT_UPD_DEV, ACT_ADD_LINK, ACT_DEL_LINK };
// one action that is saved for undo and redo
struct Action {
    // kind of the action (one of the values above)
    int kind;
    // ID of the device (used by device actions)
    int id;                      // device id (device actions)
    // device data before and after the change
    DevData before, after;       // device data before / after the change
    // link data (used by link actions)
    int from, to, cost;          // link data (link actions)
    // number of links that were removed together with a deleted device
    int nLinks;                  // links removed together with a deleted device
    // saved links: the starting device of every link
    int lf[MAX_SAVED_LINKS];
    // saved links: the end device of every link
    int lt[MAX_SAVED_LINKS];
    // saved links: the cost of every link
    int lc[MAX_SAVED_LINKS];
    // short text that is shown in the history list
    string text;                 // description shown in the history list
    // constructor: sets the starting values of an empty action
    Action() : kind(0), id(-1), from(0), to(0), cost(0), nLinks(0) {}
};
// Deque (double-ended queue) stored in a circular array.
// Used for the undo history (new actions at the back, oldest dropped at the front).
// array based deque; the array is used as a circle, so no data needs to be moved
struct ActionDeque {
    // array that holds the actions
    Action items[DEQ_CAP];
    // index of the first (oldest) action
    int front;
    // number of actions that are stored now
    int count;
    // constructor: starts empty
    ActionDeque() : front(0), count(0) {}
    // returns true when there are no actions
    bool isEmpty() const { return count == 0; }
    // returns how many actions are stored
    int size() const { return count; }
    // removes all actions
    void clear() { front = 0; count = 0; }
    // removes and returns the action at the front (the oldest one)
    Action deleteFront() {
        // save the front action to return it later
        Action a = items[front];
        // move the front forward by 1; % wraps around to 0 at the end of the array
        front = (front + 1) % DEQ_CAP;
        // one action less
        count--;
        // give back the saved action
        return a;
    }
    // removes and returns the action at the back (the newest one)
    Action deleteBack() {
        // save the back action to return it later
        Action a = items[(front + count - 1) % DEQ_CAP];
        // one action less
        count--;
        // give back the saved action
        return a;
    }
    // adds an action at the back
    void insertBack(const Action& a) {
        // if the deque is full, remove the oldest action to make room
        if (count == DEQ_CAP) deleteFront();      // full: drop the oldest action
        // put the action in the first free place after the last action
        items[(front + count) % DEQ_CAP] = a;
        // one action more
        count++;
    }
    // adds an action at the front
    void insertFront(const Action& a) {
        // if the deque is full, remove the newest action from the back
        if (count == DEQ_CAP) deleteBack();
        // move the front backward by 1 (with wrap-around)
        front = (front - 1 + DEQ_CAP) % DEQ_CAP;
        // put the action at the new front
        items[front] = a;
        // one action more
        count++;
    }
    // returns the action at position i (0 = front); wrap-around is handled by %
    const Action& at(int i) const { return items[(front + i) % DEQ_CAP]; }
};
// the undo history: a list of changes that can be undone
ActionDeque undoDeque;
// the redo history: a list of changes that were undone and can be done again
ActionDeque redoDeque;
// record a new change so it can be undone (a new change clears the redo history)
// saves a new change in the undo history
inline void historyRecord(const Action& a) {
    // add the action at the back of the undo deque
    undoDeque.insertBack(a);
    // after a new change the redo history is not valid any more, so it is cleared
    redoDeque.clear();
}
// functions defined in Module 2 but needed by Module 1
// declaration only: the full function is written in Module 2
int graphCollectLinksOf(int id, int lf[], int lt[], int lc[], int maxn);
// declaration only: the full function is written in Module 2
void graphRemoveLinksOf(int id);
// ==================================================
// MODULE 1: DEVICE MANAGEMENT AND SCAN SCHEDULER
// DEVELOPED BY: WADEEDA ABASSI
// ==================================================
// Data structures : doubly linked list, BST, circular linked list, queue
// Algorithms      : BST search, linear search, in-order traversal (recursion)
// ---- DEVICE RECORDS  (doubly linked list) ----
// one device = one node of the doubly linked list
struct Device {
    // ID of the device (also its place in the devById array)
    int id;
    // name of the device
    string name;
    // IP address as text
    string ip;
    // type of the device
    string type;
    int risk;                  // 1 (low) to 10 (high)
    // IP address changed into a number; the BST uses it to compare devices
    unsigned long ipKey;       // IP address as a number (BST key)
    // pointer to the previous device in the list
    Device* prev;
    // pointer to the next device in the list
    Device* next;
};
// devHead = the first device of the list (NULL means the list is empty)
Device* devHead = NULL;
// devTail = the last device of the list
Device* devTail = NULL;
// number of devices in the list
int devCount = 0;
// array: devById[id] gives the device with that ID directly, without searching
Device* devById[MAX_DEVICES];  // quick lookup: id -> device (array)
// the names of the device types the user can choose from
const char* DEVICE_TYPES[] = {"Server", "Firewall", "Router", "Workstation",
                              "Database", "External", "Other"};
// number of device types in the array above
const int NUM_TYPES = 7;
// ---- BST ordered by IP address ----
// one node of the BST (binary search tree) that keeps the devices ordered by IP address
struct BSTNode {
    // the IP address as a number (this is what the tree compares)
    unsigned long key;
    // ID of the device that belongs to this node
    int id;
    // pointer to the left child (smaller IP addresses)
    BSTNode* left;
    // pointer to the right child (bigger IP addresses)
    BSTNode* right;
};
// root of the tree (NULL means the tree is empty)
BSTNode* bstRoot = NULL;
// Function to insert a new device into the BST
// inserts a device in the tree recursively and returns the root of the changed tree
BSTNode* bstInsert(BSTNode* r, unsigned long key, int id) {
    // an empty place is found, so the new node goes here
    if (r == NULL) {
        // create the new node
        BSTNode* n = new BSTNode;
        // store the IP key in the node
        n->key = key;
        // store the device ID in the node
        n->id = id;
        // a new node has no left child
        n->left = NULL;
        // a new node has no right child
        n->right = NULL;
        // return the new node, so the parent can connect to it
        return n;
    }
    // a smaller key goes into the left side
    if (key < r->key) r->left = bstInsert(r->left, key, id);
    // a bigger (or equal) key goes into the right side
    else r->right = bstInsert(r->right, key, id);
    // return the unchanged root
    return r;
}
// Function to find the smallest node of a BST
// returns the node with the smallest key of a tree
BSTNode* bstMin(BSTNode* r) {
    // the smallest key is always at the far left, so keep going left
    while (r->left != NULL) r = r->left;
    // return that node
    return r;
}
// Function to delete a device from the BST
// deletes the node with the given key and returns the new root of the tree
BSTNode* bstDelete(BSTNode* r, unsigned long key) {
    // the key was not found, nothing to delete
    if (r == NULL) return NULL;
    // a smaller key means the node is on the left side
    if (key < r->key) {
        // go left and delete there
        r->left = bstDelete(r->left, key);
    // a bigger key means the node is on the right side
    } else if (key > r->key) {
        // go right and delete there
        r->right = bstDelete(r->right, key);
    // the node to delete is found (r)
    } else {
        // case 1: no left child, so the right child (or NULL) takes its place
        if (r->left == NULL) {            // 0 children, or only a right child
            // keep the right child
            BSTNode* t = r->right;
            // free the memory of the node
            delete r;
            // the right child replaces the deleted node
            return t;
        }
        // case 2: no right child, so the left child takes its place
        if (r->right == NULL) {           // only a left child
            // keep the left child
            BSTNode* t = r->left;
            // free the memory of the node
            delete r;
            // the left child replaces the deleted node
            return t;
        }
        // case 3: two children; find the smallest node of the right side
        BSTNode* s = bstMin(r->right);    // 2 children: use the in-order successor
        // copy the key of that node to the current node
        r->key = s->key;
        // copy the device ID of that node to the current node
        r->id = s->id;
        // now delete the copied node from the right side
        r->right = bstDelete(r->right, s->key);
    }
    // return the root of the changed tree
    return r;
}
// Function to search a device by IP address in the BST.
// When show is true, every visited node is printed. Returns the device id or -1.
// searches for a key in the tree; returns the device ID or -1 if it is not found
int bstSearch(unsigned long key, bool show) {
    // start from the root
    BSTNode* cur = bstRoot;
    // counts the nodes that are visited
    int steps = 0;
    // continue until there are no more nodes to visit
    while (cur != NULL) {
        // one more node is visited
        steps++;
        // find the device of the current node
        Device* d = devById[cur->id];
        // IP text of the device ("?" if the device is not found)
        string ip = d ? d->ip : "?";
        // the key is equal, so the device is found
        if (key == cur->key) {
            // print the step only when show is true
            if (show) {
                // print the step header with the IP and the name of the device
                stepHeader(steps, "VISIT", COL_CYAN, ip, d ? d->name : string("?"));
                // print the decision in green
                stepField("Decision", "FOUND - this is the device", COL_GREEN);
                // empty line between the steps
                cout << "\n";
            }
            // return the ID of the device that was found
            return cur->id;
        }
        // the key is smaller, so the device can only be on the left side
        if (key < cur->key) {
            // print the step only when show is true
            if (show) {
                // print the step header with the IP and the name of the device
                stepHeader(steps, "VISIT", COL_CYAN, ip, d ? d->name : string("?"));
                // print the decision in yellow
                stepField("Decision", "searched IP is smaller, go LEFT", COL_YELLOW);
                // empty line between the steps
                cout << "\n";
            }
            // move to the left child
            cur = cur->left;
        // the key is bigger, so the device can only be on the right side
        } else {
            // print the step only when show is true
            if (show) {
                // print the step header with the IP and the name of the device
                stepHeader(steps, "VISIT", COL_CYAN, ip, d ? d->name : string("?"));
                // print the decision in yellow
                stepField("Decision", "searched IP is bigger, go RIGHT", COL_YELLOW);
                // empty line between the steps
                cout << "\n";
            }
            // move to the right child
            cur = cur->right;
        }
    }
    // the loop ended without a match, so the device does not exist
    if (show) {
        // print a red banner with the number of steps
        stepBanner("NOT FOUND after " + itos(steps) + " step(s)", COL_RED);
        // empty line
        cout << "\n";
    }
    // -1 means "not found"
    return -1;
}
// ---- DEVICE TABLE HELPERS (the same table style is used everywhere) ----
// width of the table columns: ID, Device, IP Address, Type, Risk
const int DEV_W[5] = {4, 16, 16, 13, 6};
// prints the table heading; the first column name can change (ID, No, and so on)
void deviceTableHeader(const string& firstColumn) {
    // build the heading row and print it
    tableHeader(Row().add(firstColumn).add("Device").add("IP Address").add("Type").add("Risk"), DEV_W);
}
// prints one device as a table row
void deviceTableRow(const string& first, const Device* d) {
    // build the row: first cell, name, IP, type and risk (the risk uses its own colour)
    tableRow(Row().add(first).add(d->name).add(d->ip).add(d->type).add(itos(d->risk), riskColor(d->risk)), DEV_W);
}
// prints the bottom border of the device table
void deviceTableEnd() {
    // print the border line with 5 columns
    tableLine(DEV_W, 5);
}
// Function to do an in-order traversal (recursion): prints devices sorted by IP address
// visits the left side, then the node, then the right side (this order gives sorted IP addresses)
void bstInorder(BSTNode* r, int& n) {
    // stop when the node is empty
    if (r == NULL) return;
    // first visit everything on the left side (smaller IP addresses)
    bstInorder(r->left, n);
    // count this device
    n++;
    // print this device as a table row
    deviceTableRow(itos(n), devById[r->id]);
    // then visit everything on the right side (bigger IP addresses)
    bstInorder(r->right, n);
}
// ---- SCAN SCHEDULER : circular linked list, queue, and scan history ----
// one node of the circular list: the scan order of the devices
struct ScanNode {            // circular singly linked list (round-robin order)
    // device ID
    int id;
    // pointer to the next node (the last node points back to the first)
    ScanNode* next;
};
// scanTail = the last node; scanTail->next is the first node
ScanNode* scanTail = NULL;   // tail->next is the head
// scanCur = the device that will be scanned next
ScanNode* scanCur = NULL;    // next device to scan
// one node of the queue: a pending scan request
struct QNode {               // queue of pending scan requests
    // device ID to scan
    int id;
    // pointer to the next request in the queue
    QNode* next;
};
// qFront = first request (leaves first)
QNode* qFront = NULL;
// qRear = last request (new requests join here)
QNode* qRear = NULL;
// number of requests in the queue
int qCount = 0;
// one node of the scan history list (doubly linked)
struct HistNode {            // doubly linked list: scan history
    // scan number
    int num;
    // name of the scanned device
    string name;
    // IP address of the scanned device
    string ip;
    // result text of the scan
    string result;
    int level;               // 0 = ok, 1 = warning, 2 = critical
    // pointer to the previous scan record
    HistNode* prev;
    // pointer to the next scan record
    HistNode* next;
};
// first scan record
HistNode* histHead = NULL;
// last scan record
HistNode* histTail = NULL;
// number of scan records
int histCount = 0;
// counts all scans that are done (used for the scan numbers)
int scanCounter = 0;
// Function to add a device to the circular linked list
// adds a device at the end of the circular list
void scanListAdd(int id) {
    // create a new node
    ScanNode* n = new ScanNode;
    // store the device ID
    n->id = id;
    // if the list is empty
    if (scanTail == NULL) {
        // the only node points to itself, so the list is a circle
        n->next = n;
        // it is the tail
        scanTail = n;
        // and it is the first device to scan
        scanCur = n;
    // the list already has nodes
    } else {
        // the new node points to the head (the node after the tail)
        n->next = scanTail->next;
        // the old tail points to the new node
        scanTail->next = n;
        // the new node becomes the tail
        scanTail = n;
    }
}
// Function to remove a device from the circular linked list
// removes a device from the circular list
void scanListRemove(int id) {
    // an empty list, nothing to remove
    if (scanTail == NULL) return;
    // prev stays one node behind cur
    ScanNode* prev = scanTail;
    // cur starts at the head
    ScanNode* cur = scanTail->next;
    // go round the circle once
    do {
        // if this node holds the device to remove
        if (cur->id == id) {
            // the node points to itself, so it is the only node
            if (cur == prev) {            // it was the only node
                // the list becomes empty
                scanTail = NULL;
                // nothing to scan any more
                scanCur = NULL;
            } else {
                // the previous node skips the removed node
                prev->next = cur->next;
                // if the tail is removed, the previous node becomes the tail
                if (cur == scanTail) scanTail = prev;
                // if this was the next device to scan, move to the one after it
                if (scanCur == cur) scanCur = cur->next;
            }
            // free the memory of the node
            delete cur;
            // stop, the job is done
            return;
        }
        // move prev one step forward
        prev = cur;
        // move cur one step forward
        cur = cur->next;
    // stop when the whole circle was checked
    } while (prev != scanTail);
}
// Function to add a scan request at the rear of the queue (enqueue)
// adds a scan request at the rear of the queue
void enqueueScan(int id) {
    // create a new node
    QNode* n = new QNode;
    // store the device ID
    n->id = id;
    // the new node is the last one, so it points to nothing
    n->next = NULL;
    // if the queue was empty, the new node is both front and rear
    if (qRear == NULL) { qFront = n; qRear = n; }
    // otherwise link it after the old rear and make it the new rear
    else { qRear->next = n; qRear = n; }
    // one more request in the queue
    qCount++;
}
// Function to take the scan request at the front of the queue (dequeue)
// removes the request at the front of the queue and returns its device ID
int dequeueScan() {
    // n = the front node
    QNode* n = qFront;
    // save the device ID to return it later
    int id = n->id;
    // the second node becomes the front
    qFront = n->next;
    // if the queue is empty now, the rear is empty too
    if (qFront == NULL) qRear = NULL;
    // free the memory of the old front node
    delete n;
    // one request less
    qCount--;
    // return the device ID
    return id;
}
// ---- RAW DEVICE OPERATIONS (no undo recording; also used by undo/redo) ----
// finds the first free ID (a free place in the devById array)
int allocId() {
    // check the places one by one
    for (int i = 0; i < MAX_DEVICES; i++)
        // a NULL place is free, so return its number
        if (devById[i] == NULL) return i;
    // no free place (the network is full)
    return -1;
}
// copies the data of a device into a DevData object
DevData toDevData(const Device* d) {
    // x is the copy
    DevData x;
    // copy the name
    x.name = d->name;
    // copy the IP
    x.ip = d->ip;
    // copy the type
    x.type = d->type;
    // copy the risk
    x.risk = d->risk;
    // return the copy
    return x;
}
// Function to insert a new device at the end of the doubly linked list
// adds a new device at the end of the doubly linked list and also in the BST and the scan list
Device* addDeviceRaw(int id, const DevData& d) {
    // create the new device
    Device* n = new Device;
    // store the ID
    n->id = id;
    // store the name
    n->name = d.name;
    // store the IP
    n->ip = d.ip;
    // store the type
    n->type = d.type;
    // store the risk
    n->risk = d.risk;
    // start the key from 0
    n->ipKey = 0;
    // turn the IP text into its number key
    parseIP(d.ip, n->ipKey);
    // the new device is the last one, so there is no next device
    n->next = NULL;
    // its previous device is the old tail
    n->prev = devTail;
    // if the list was not empty, the old tail points to the new device
    if (devTail != NULL) devTail->next = n;
    // otherwise the new device is also the head
    else devHead = n;
    // the new device becomes the tail
    devTail = n;
    // save it in the lookup array
    devById[id] = n;
    // one more device
    devCount++;
    // insert the device in the BST
    bstRoot = bstInsert(bstRoot, n->ipKey, id);
    // insert the device in the scan cycle
    scanListAdd(id);
    // return the new device
    return n;
}
// Function to delete a device from the list, the BST and the scan cycle
// removes a device from the list, the BST and the scan cycle
void deleteDeviceRaw(int id) {
    // n = the device to remove
    Device* n = devById[id];
    // nothing to do if there is no such device
    if (n == NULL) return;
    // connect the previous device to the next one (or move the head)
    if (n->prev != NULL) n->prev->next = n->next; else devHead = n->next;
    // connect the next device to the previous one (or move the tail)
    if (n->next != NULL) n->next->prev = n->prev; else devTail = n->prev;
    // remove it from the BST
    bstRoot = bstDelete(bstRoot, n->ipKey);
    // remove it from the scan cycle
    scanListRemove(id);
    // clear its place in the lookup array
    devById[id] = NULL;
    // one device less
    devCount--;
    // free the memory of the device
    delete n;
}
// Function to update the information of a device
// changes the data of a device
void updateDeviceRaw(int id, const DevData& d) {
    // n = the device to change
    Device* n = devById[id];
    // nothing to do if there is no such device
    if (n == NULL) return;
    // if the IP address is different, the BST must be updated
    if (n->ip != d.ip) {
        // remove the old key from the BST
        bstRoot = bstDelete(bstRoot, n->ipKey);
        // store the new IP text
        n->ip = d.ip;
        // calculate the new key
        parseIP(d.ip, n->ipKey);
        // insert the new key in the BST
        bstRoot = bstInsert(bstRoot, n->ipKey, id);
    }
    // change the name
    n->name = d.name;
    // change the type
    n->type = d.type;
    // change the risk
    n->risk = d.risk;
}
// Function to search a device by name using LINEAR SEARCH (case-insensitive).
// comparisons returns how many devices were checked.
// linear search: checks the devices one by one from the head until the name matches
Device* findByName(const string& name, int& comparisons) {
    // reset the counter
    comparisons = 0;
    // want = the searched name in small letters, so the search ignores capital letters
    string want = toLower(name);
    // go through the list from the head to the end
    for (Device* d = devHead; d != NULL; d = d->next) {
        // count this comparison
        comparisons++;
        // if the names match, return this device
        if (toLower(d->name) == want) return d;
    }
    // nothing was found
    return NULL;
}
// ---- DISPLAY HELPERS ----
// Function to display all devices in a table
// prints all devices in a table
void showDevicesTable() {
    // if there are no devices
    if (devCount == 0) {
        // show an information message
        msgInfo("No devices yet. Add a device or load the demo network.");
        // stop
        return;
    }
    // print the table heading
    deviceTableHeader("ID");
    // print one row for every device in the list
    for (Device* d = devHead; d != NULL; d = d->next) deviceTableRow(itos(d->id), d);
    // print the bottom border
    deviceTableEnd();
}
// ask the user for a device id; returns -1 if cancelled
// asks for a device ID and returns it; returns -1 if the user presses Enter; 'exclude' is an ID that is not allowed
int chooseDevice(const string& prompt, int exclude) {
    // repeat until a correct ID or Enter is given
    while (true) {
        // read the ID as text
        string s = readLine("  " + padRight(prompt, 22) + ": ");
        // an empty input means the user cancelled
        if (s.empty()) return -1;
        // v will hold the number
        int v = 0;
        // the input must be a number, inside the range, and the device must exist
        if (!parseInt(s, v) || v < 0 || v >= MAX_DEVICES || devById[v] == NULL) {
            // show an error message
            msgErr("No device with that ID. (Press Enter to cancel)");
            // ask again
            continue;
        }
        // if the chosen device is the one that is not allowed
        if (v == exclude) {
            // show an error message
            msgErr("Please choose a different device.");
            // ask again
            continue;
        }
        // the ID is correct, so return it
        return v;
    }
}
// show the device types and read the choice
// shows the device types with numbers and returns the chosen type position (0 to 6)
int chooseType() {
    // print the heading of the list
    cout << "  Types: ";
    // print every type as number=name
    for (int i = 0; i < NUM_TYPES; i++) cout << (i + 1) << "=" << DEVICE_TYPES[i] << "  ";
    // go to the next line
    cout << "\n";
    // read a number from 1 to 7 and subtract 1, because arrays start from 0
    return readInt("  Enter Device Type (1-" + itos(NUM_TYPES) + ") : ", 1, NUM_TYPES) - 1;
}
// ---- DEVICE MENU ACTIONS ----
// Function to add a new device
// adds a new device after reading and checking its data
void addDeviceUI() {
    // print the heading
    printSub("Add new device");
    // the network is full, so no new device can be added
    if (devCount >= MAX_DEVICES) { msgErr("The network is full (maximum " + itos(MAX_DEVICES) + " devices)."); return; }
    // d will hold the data of the new device
    DevData d;
    // cmp is needed by findByName, but its value is not used here
    int cmp = 0;
    // repeat until a valid name is entered
    while (true) {
        // read the name
        d.name = readLine("  Enter Device Name   : ");
        // a name cannot be empty
        if (d.name.empty()) { msgErr("Name cannot be empty."); continue; }
        // a name cannot contain spaces
        if (d.name.find(' ') != string::npos) { msgErr("Use a name without spaces (example: Web-Server)."); continue; }
        // a name cannot be used twice
        if (findByName(d.name, cmp) != NULL) { msgErr("A device with this name already exists."); continue; }
        // the name is correct, so leave the loop
        break;
    }
    // key will hold the IP address as a number
    unsigned long key = 0;
    // repeat until a valid IP address is entered
    while (true) {
        // read the IP address
        d.ip = readLine("  Enter IP Address    : ");
        // the IP address must have a correct format
        if (!parseIP(d.ip, key)) { msgErr("Invalid IP address. Example: 192.168.1.10"); continue; }
        // search the BST to check that no other device uses this IP
        if (bstSearch(key, false) != -1) { msgErr("This IP address is already used by another device."); continue; }
        // the IP is correct, so leave the loop
        break;
    }
    // let the user choose the type and save its name
    d.type = DEVICE_TYPES[chooseType()];
    // read the risk score from 1 to 10
    d.risk = readInt("  Enter Risk Score    : ", 1, 10);
    // find a free ID for the new device
    int id = allocId();
    // add the device in the list, the BST and the scan cycle
    addDeviceRaw(id, d);
    // prepare an undo record for this change
    Action a;
    // the action is "add device"
    a.kind = ACT_ADD_DEV;
    // save the ID of the device
    a.id = id;
    // save the data of the new device
    a.after = d;
    // text for the history list
    a.text = "Add device " + d.name;
    // save the action in the undo history
    historyRecord(a);
    // go to the next line
    cout << "\n";
    // print a green label
    printTag("DEVICE REGISTERED", COL_GREEN);
    // show the name and the ID of the device
    cout << d.name << " received ID " << id << ".\n";
    // show the success message
    msgOk("Device added successfully!");
}
// Function to delete a device (its links are removed too)
// deletes a device together with its links
void deleteDeviceUI() {
    // print the heading
    printSub("Delete device");
    // no devices, so nothing to delete
    if (devCount == 0) { msgErr("There are no devices to delete."); return; }
    // show the devices so the user can see the IDs
    showDevicesTable();
    // go to the next line
    cout << "\n";
    // ask which device must be deleted
    int id = chooseDevice("Device ID to delete", -1);
    // the user pressed Enter, so cancel
    if (id < 0) return;
    // d = the chosen device
    Device* d = devById[id];
    // ask for confirmation before deleting
    if (!readYesNo("  Delete " + d->name + " and all its links? (y/n) : ")) { msgInfo("Cancelled."); return; }
    // prepare an undo record for this change
    Action a;
    // the action is "delete device"
    a.kind = ACT_DEL_DEV;
    // save the ID of the device
    a.id = id;
    // save the data of the device so undo can bring it back
    a.before = toDevData(d);
    // save the links of the device too (collected from the graph of Module 2)
    a.nLinks = graphCollectLinksOf(id, a.lf, a.lt, a.lc, MAX_SAVED_LINKS);
    // text for the history list
    a.text = "Delete device " + d->name + " (and " + itos(a.nLinks) + " link(s))";
    // save the name, because the device will be deleted
    string name = d->name;
    // remove the links of the device from the graph
    graphRemoveLinksOf(id);
    // remove the device from the list, the BST and the scan cycle
    deleteDeviceRaw(id);
    // save the action in the undo history
    historyRecord(a);
    // show the success message
    msgOk("Device " + name + " deleted successfully!");
}
// Function to update a device
// changes the data of a device
void updateDeviceUI() {
    // print the heading
    printSub("Update device");
    // no devices, so nothing to update
    if (devCount == 0) { msgErr("There are no devices to update."); return; }
    // show the devices so the user can see the IDs
    showDevicesTable();
    // go to the next line
    cout << "\n";
    // ask which device must be updated
    int id = chooseDevice("Device ID to update", -1);
    // the user pressed Enter, so cancel
    if (id < 0) return;
    // d = the chosen device
    Device* d = devById[id];
    // before = the data before the change
    DevData before = toDevData(d);
    // after = a copy of the old data; only the changed parts will be replaced
    DevData after = before;
    // tell the user that Enter keeps the old value
    msgInfo("Press Enter to keep the current value.");
    // go to the next line
    cout << "\n";
    // repeat until a valid name is entered or Enter is pressed
    while (true) {
        // read the new name
        string s = readLine("  New Name [" + before.name + "] : ");
        // Enter keeps the old name
        if (s.empty()) break;
        // a name cannot contain spaces
        if (s.find(' ') != string::npos) { msgErr("Use a name without spaces."); continue; }
        // cmp is needed by findByName, but its value is not used here
        int cmp = 0;
        // search for another device with the same name
        Device* other = findByName(s, cmp);
        // the name is not allowed if another device already has it
        if (other != NULL && other->id != id) { msgErr("A device with this name already exists."); continue; }
        // save the new name
        after.name = s;
        // leave the loop
        break;
    }
    // repeat until a valid IP is entered or Enter is pressed
    while (true) {
        // read the new IP
        string s = readLine("  New IP [" + before.ip + "] : ");
        // Enter keeps the old IP
        if (s.empty()) break;
        // key will hold the IP address as a number
        unsigned long key = 0;
        // the IP address must have a correct format
        if (!parseIP(s, key)) { msgErr("Invalid IP address."); continue; }
        // search the BST to see who uses this IP
        int owner = bstSearch(key, false);
        // the IP is not allowed if another device already uses it
        if (owner != -1 && owner != id) { msgErr("This IP address is already used."); continue; }
        // save the new IP
        after.ip = s;
        // leave the loop
        break;
    }
    // ask if the type must change
    if (readYesNo("  Change the type (now " + before.type + ")? (y/n) : "))
        // let the user choose the new type
        after.type = DEVICE_TYPES[chooseType()];
    // repeat until a valid risk is entered or Enter is pressed
    while (true) {
        // read the new risk
        string s = readLine("  New Risk [" + itos(before.risk) + "] : ");
        // Enter keeps the old risk
        if (s.empty()) break;
        // v will hold the number
        int v = 0;
        // the risk must be a number from 1 to 10
        if (!parseInt(s, v) || v < 1 || v > 10) { msgErr("Invalid risk score. Enter a number from 1 to 10."); continue; }
        // save the new risk
        after.risk = v;
        // leave the loop
        break;
    }
    // if all four values are still the same, nothing was changed
    if (after.name == before.name && after.ip == before.ip && after.type == before.type && after.risk == before.risk) {
        // tell the user
        msgInfo("Nothing was changed.");
        // stop without saving an undo record
        return;
    }
    // apply the change
    updateDeviceRaw(id, after);
    // prepare an undo record for this change
    Action a;
    // the action is "update device"
    a.kind = ACT_UPD_DEV;
    // save the ID of the device
    a.id = id;
    // save the data before the change
    a.before = before;
    // save the data after the change
    a.after = after;
    // text for the history list
    a.text = "Update device " + before.name;
    // save the action in the undo history
    historyRecord(a);
    // show the success message
    msgOk("Device updated successfully!");
}
// Function to display the devices from head to tail
// shows the devices from the head to the tail
void displayForwardUI() {
    // print the heading
    printSub("All registered devices (head to tail)");
    // print the table
    showDevicesTable();
}
// Function to display the devices from tail to head (using the prev pointers)
// shows the devices from the tail to the head
void displayBackwardUI() {
    // print the heading
    printSub("All registered devices (tail to head)");
    // no devices, so there is nothing to show
    if (devCount == 0) { msgInfo("No devices yet."); return; }
    // print the table heading
    deviceTableHeader("ID");
    // start at the tail and follow the prev pointers until the head is passed
    for (Device* d = devTail; d != NULL; d = d->prev) deviceTableRow(itos(d->id), d);
    // print the bottom border
    deviceTableEnd();
}
// Function to search a device by IP address (BST search)
// searches a device by its IP address
void searchByIpUI() {
    // print the heading
    printSub("Search device by IP address (BST)");
    // no devices, so there is nothing to search
    if (devCount == 0) { msgInfo("No devices yet."); return; }
    // read the IP address
    string ip = readLine("  Enter IP Address    : ");
    // key will hold the IP address as a number
    unsigned long key = 0;
    // the IP address must have a correct format
    if (!parseIP(ip, key)) { msgErr("Invalid IP address."); return; }
    // go to the next line
    cout << "\n";
    // search the BST and show the steps
    int id = bstSearch(key, true);
    // go to the next line
    cout << "\n";
    // if a device was found
    if (id >= 0) {
        // print the table heading
        deviceTableHeader("ID");
        // print the row of the device
        deviceTableRow(itos(id), devById[id]);
        // print the bottom border
        deviceTableEnd();
    } else {
        // no device has this IP
        msgErr("No device has this IP address.");
    }
}
// Function to search a device by name (linear search)
// searches a device by its name
void searchByNameUI() {
    // print the heading
    printSub("Search device by name (linear search)");
    // no devices, so there is nothing to search
    if (devCount == 0) { msgInfo("No devices yet."); return; }
    // read the name
    string name = readLine("  Enter Device Name   : ");
    // cmp will hold the number of devices that were compared
    int cmp = 0;
    // linear search by name
    Device* d = findByName(name, cmp);
    // show how many devices were compared
    cout << "\n  Devices compared : " << cmp << "\n\n";
    // if a device was found
    if (d != NULL) {
        // print the table heading
        deviceTableHeader("ID");
        // print the row of the device
        deviceTableRow(itos(d->id), d);
        // print the bottom border
        deviceTableEnd();
    } else {
        // no device has this name
        msgErr("No device with this name.");
    }
}
// Function to show the devices sorted by IP address (BST in-order traversal)
// shows all devices ordered by IP address
void sortedByIpUI() {
    // print the heading
    printSub("Devices sorted by IP address (BST in-order)");
    // no devices, so there is nothing to show
    if (devCount == 0) { msgInfo("No devices yet."); return; }
    // print the table heading (the first column is the row number)
    deviceTableHeader("No.");
    // n counts the printed rows
    int n = 0;
    // in-order traversal of the BST prints the devices in sorted order
    bstInorder(bstRoot, n);
    // print the bottom border
    deviceTableEnd();
}
// ---- SCAN SCHEDULER SCREENS ----
// width of the columns of the scan table: Scan, Device, IP Address, Result
const int SCAN_W[4] = {6, 12, 15, 30};
// prints the heading of the scan table
void scanTableHeader() {
    // build the heading row and print it
    tableHeader(Row().add("Scan").add("Device").add("IP Address").add("Result"), SCAN_W);
}
// prints one scan record as a table row
void scanTableRow(const HistNode* h) {
    // choose the colour: red = critical, yellow = warning, green = ok
    int col = (h->level == 2) ? COL_RED : (h->level == 1 ? COL_YELLOW : COL_GREEN);
    // build the row: scan number, name, IP and result (the result uses the colour)
    tableRow(Row().add("#" + itos(h->num)).add(h->name).add(h->ip).add(h->result, col), SCAN_W);
}
// Function to scan one device and store the result in the scan history
// scans one device and saves the result at the end of the scan history list
HistNode* performScan(Device* d) {
    // the default result is OK
    string res = "OK: no issues found";
    // level 0 = ok, 1 = warning, 2 = critical
    int level = 0;
    // risk 8 or more is critical
    if (d->risk >= 8) { res = "CRITICAL: weak configuration"; level = 2; }
    // risk 5 to 7 is a warning
    else if (d->risk >= 5) { res = "WARNING: outdated software"; level = 1; }
    // create a new history node
    HistNode* h = new HistNode;
    // increase the scan counter and use it as the scan number
    h->num = ++scanCounter;
    // save the name of the device
    h->name = d->name;
    // save the IP of the device
    h->ip = d->ip;
    // save the result text
    h->result = res;
    // save the level
    h->level = level;
    // the new record is the last one, so there is no next record
    h->next = NULL;
    // its previous record is the old tail
    h->prev = histTail;
    // link it after the old tail (or make it the head if the list was empty)
    if (histTail != NULL) histTail->next = h; else histHead = h;
    // the new record becomes the tail
    histTail = h;
    // one more record
    histCount++;
    // return the new record
    return h;
}
// Function to show the circular scan cycle
// prints the circle of devices and marks the next one to scan
void showScanCycle() {
    // an empty circle, nothing to show
    if (scanTail == NULL) return;
    // print the heading of the cycle
    cout << "\n  Scan cycle (circular list):\n  ";
    // start at the head (the node after the tail)
    ScanNode* n = scanTail->next;
    // go round the circle once
    do {
        // the next device to scan is printed in green
        if (n == scanCur) setColor(COL_GREEN);
        // print the device name; the next device gets a * after its name
        cout << "[" << devById[n->id]->name << (n == scanCur ? "*" : "") << "]";
        // back to normal colour
        setColor(COL_DEFAULT);
        // print the arrow to the next device
        cout << " -> ";
        // move to the next node
        n = n->next;
    // stop when the head is reached again
    } while (n != scanTail->next);
    // show that the circle goes back to the start
    cout << "(back to start)\n";
    // explain the * sign
    cout << "  (* = next device to scan)\n";
}
// Function to scan the next device in the circular list
// scans the next device of the circular list
void scanNextUI() {
    // print the heading
    printSub("Scan next device (round-robin)");
    // nothing to scan when the circle is empty
    if (scanCur == NULL) { msgErr("There are no devices to scan."); return; }
    // print a yellow label
    printTag("SCANNING DEVICE", COL_YELLOW);
    // go to the next line
    cout << "\n\n";
    // scan the device that scanCur points to
    HistNode* h = performScan(devById[scanCur->id]);
    // move scanCur to the next device in the circle
    scanCur = scanCur->next;
    // print the table heading
    scanTableHeader();
    // print the result of the scan
    scanTableRow(h);
    // print the bottom border
    tableLine(SCAN_W, 4);
    // show the circle with the new position
    showScanCycle();
}
// Function to scan every device once
// scans every device one time
void scanRoundUI() {
    // print the heading
    printSub("Full scan round");
    // nothing to scan when the circle is empty
    if (scanCur == NULL) { msgErr("There are no devices to scan."); return; }
    // print a yellow label
    printTag("SCANNING DEVICE", COL_YELLOW);
    // go to the next line
    cout << "\n\n";
    // print the table heading
    scanTableHeader();
    // n = number of devices (every device is scanned once)
    int n = devCount;
    // repeat n times
    for (int i = 0; i < n; i++) {
        // scan the current device
        HistNode* h = performScan(devById[scanCur->id]);
        // move to the next device in the circle
        scanCur = scanCur->next;
        // print the result of the scan
        scanTableRow(h);
    }
    // print the bottom border
    tableLine(SCAN_W, 4);
    // go to the next line
    cout << "\n";
    // show how many devices were scanned
    msgOk("Scan round finished: " + itos(n) + " device(s) scanned.");
}
// Function to display the pending scan requests
// shows the pending scan requests of the queue
void showQueueUI() {
    // print the heading
    printSub("Pending scan requests (queue)");
    // nothing to show when the queue is empty
    if (qCount == 0) { msgInfo("The scan queue is empty."); return; }
    // width of the columns: Position, Device, IP Address
    const int w[3] = {10, 16, 16};
    // print the table heading
    tableHeader(Row().add("Position").add("Device").add("IP Address"), w);
    // pos = position of the request in the queue
    int pos = 1;
    // go from the front to the rear of the queue
    for (QNode* q = qFront; q != NULL; q = q->next, pos++) {
        // find the device of the request
        Device* d = devById[q->id];
        // label of the position: the first is the front and the last is the rear
        string label = (pos == 1) ? "1 (front)" : (pos == qCount ? itos(pos) + " (rear)" : itos(pos));
        // print the row (the device may have been deleted after the request)
        tableRow(Row().add(label).add(d ? d->name : string("(deleted)")).add(d ? d->ip : string("-")), w);
    }
    // print the bottom border
    tableLine(w, 3);
}
// Function to add a scan request to the queue (enqueue)
// adds a scan request at the rear of the queue
void requestScanUI() {
    // print the heading
    printSub("Add scan request");
    // no devices, so nothing to scan
    if (devCount == 0) { msgErr("There are no devices."); return; }
    // show the devices so the user can see the IDs
    showDevicesTable();
    // go to the next line
    cout << "\n";
    // ask which device must be scanned
    int id = chooseDevice("Device ID to scan", -1);
    // the user pressed Enter, so cancel
    if (id < 0) return;
    // add the request at the rear of the queue
    enqueueScan(id);
    // show the success message
    msgOk("ENQUEUE: scan request for " + devById[id]->name + " added.");
    // show the queue
    showQueueUI();
}
// Function to process the scan queue (dequeue until it is empty)
// takes the requests from the front of the queue one by one and scans them
void processQueueUI() {
    // print the heading
    printSub("Process scan queue (first come, first served)");
    // nothing to process when the queue is empty
    if (qCount == 0) { msgInfo("The scan queue is empty."); return; }
    // print a yellow label
    printTag("SCANNING QUEUE", COL_YELLOW);
    // go to the next line
    cout << "\n\n";
    // print the table heading
    scanTableHeader();
    // skipped counts the requests of devices that were deleted
    int skipped = 0;
    // repeat until the queue is empty
    while (qCount > 0) {
        // take the request at the front
        int id = dequeueScan();
        // a deleted device cannot be scanned, so skip it
        if (devById[id] == NULL) { skipped++; continue; }
        // scan the device and print the result
        scanTableRow(performScan(devById[id]));
    }
    // print the bottom border
    tableLine(SCAN_W, 4);
    // go to the next line
    cout << "\n";
    // tell the user if some requests were skipped
    if (skipped > 0) msgWarn(itos(skipped) + " request(s) skipped because the device was deleted.");
    // show the success message
    msgOk("The scan queue is now empty.");
}
// Function to browse the scan history forward and backward (doubly linked list)
// lets the user move through the scan history one record at a time
void browseHistoryUI() {
    // print the heading
    printSub("Scan history (doubly linked list)");
    // no scans yet, so nothing to show
    if (histTail == NULL) { msgInfo("No scans yet. Run a scan first."); return; }
    // start with the newest record (the tail)
    HistNode* cur = histTail;
    // repeat until the user quits
    while (true) {
        // show which record is shown and how many there are
        cout << "  Entry " << cur->num << " of " << histCount << "\n";
        // print the table heading
        scanTableHeader();
        // print the record
        scanTableRow(cur);
        // print the bottom border
        tableLine(SCAN_W, 4);
        // ask what to do next (P = older, N = newer, Q = quit)
        string s = toLower(readLine("\n  [P]revious (older)  [N]ext (newer)  [Q]uit : "));
        // go to the next line
        cout << "\n";
        // Q leaves the loop
        if (s == "q") break;
        // P moves to the older record
        if (s == "p") {
            // follow the prev pointer; if there is no older record, tell the user
            if (cur->prev != NULL) cur = cur->prev; else msgInfo("This is the oldest scan.");
        // N moves to the newer record
        } else if (s == "n") {
            // follow the next pointer; if there is no newer record, tell the user
            if (cur->next != NULL) cur = cur->next; else msgInfo("This is the newest scan.");
        // any other input is wrong
        } else {
            // show a red warning
            printTag("WARNING: INVALID INPUT", COL_RED);
            // tell the user what to type
            cout << "Type P, N or Q.\n";
        }
    }
}
// ---- MODULE 1 MENU ----
// the menu of Module 1 (device management and scan scheduler)
void module1Menu() {
    // repeat until the user chooses to go back
    while (true) {
        // clear the screen
        clearScreen();
        // print the title of the module
        printTitle("MODULE 1 : DEVICE MANAGEMENT AND SCAN SCHEDULER", COL_CYAN);
        // go to the next line
        cout << "\n";
        // magenta sub-heading for the first group of options
        setColor(COL_MAGENTA); cout << "  DEVICE MANAGEMENT\n"; setColor(COL_DEFAULT);
        // option 1
        menuItem("1", "Add device");
        // option 2
        menuItem("2", "Delete device");
        // option 3
        menuItem("3", "Update device");
        // option 4
        menuItem("4", "Display all devices (head to tail)");
        // option 5
        menuItem("5", "Display all devices (tail to head)");
        // option 6
        menuItem("6", "Search by IP address (BST search)");
        // option 7
        menuItem("7", "Search by name (linear search)");
        // option 8
        menuItem("8", "Devices sorted by IP (BST in-order)");
        // go to the next line
        cout << "\n";
        // magenta sub-heading for the second group of options
        setColor(COL_MAGENTA); cout << "  SCAN SCHEDULER\n"; setColor(COL_DEFAULT);
        // option 9
        menuItem("9", "Scan next device (circular list)");
        // option 10
        menuItem("10", "Run a full scan round");
        // option 11
        menuItem("11", "Add a scan request (queue)");
        // option 12
        menuItem("12", "Process the scan queue");
        // option 13
        menuItem("13", "Show the scan queue");
        // option 14
        menuItem("14", "Browse scan history (forward / backward)");
        // go to the next line
        cout << "\n";
        // option 0 goes back to the main menu
        menuItem("0", "BACK TO MAIN MENU");
        // go to the next line
        cout << "\n";
        // read the choice (0 to 14)
        int c = readInt("  Select an option : ", 0, 14);
        // 0 leaves this menu and goes back to the main menu
        if (c == 0) return;
        // clear the screen again
        clearScreen();
        // print the title again
        printTitle("MODULE 1 : DEVICE MANAGEMENT AND SCAN SCHEDULER", COL_CYAN);
        // call the function that belongs to the chosen option
        switch (c) {
            // add a device
            case 1: addDeviceUI(); break;
            // delete a device
            case 2: deleteDeviceUI(); break;
            // update a device
            case 3: updateDeviceUI(); break;
            // show the devices from head to tail
            case 4: displayForwardUI(); break;
            // show the devices from tail to head
            case 5: displayBackwardUI(); break;
            // search by IP address
            case 6: searchByIpUI(); break;
            // search by name
            case 7: searchByNameUI(); break;
            // show the devices sorted by IP address
            case 8: sortedByIpUI(); break;
            // scan the next device
            case 9: scanNextUI(); break;
            // scan every device once
            case 10: scanRoundUI(); break;
            // add a scan request
            case 11: requestScanUI(); break;
            // process the scan queue
            case 12: processQueueUI(); break;
            // show the scan queue
            case 13: showQueueUI(); break;
            // browse the scan history
            case 14: browseHistoryUI(); break;
        }
        // wait for Enter, then show the menu again
        pauseScreen();
    }
}
// ==================================================
// MODULE 2: NETWORK TOPOLOGY, UNDO AND REPORTS
// DEVELOPED BY: MARYAM MANZOOR
// ==================================================
// Data structures : graph (linked-list adjacency lists), circular queue, deque
// Algorithms      : BFS, merge sort (recursion)
// ---- GRAPH : adjacency lists (one linked list of links per device) ----
//  Links are one-way (attacker direction). cost = difficulty 1..10
// one link (edge) of the graph; the links are one-way, from the attacker's side to the target
struct Edge {
    // ID of the device where the link goes to
    int to;
    // difficulty of the link (1 = easy for the attacker, 10 = hard)
    int cost;
    // pointer to the next link of the same device
    Edge* next;
};
// adjacency lists: adj[i] points to the first link that leaves device i
Edge* adj[MAX_DEVICES];   // adj[i] = first link leaving device i
// Function to check if a link already exists
// returns true if a link from 'from' to 'to' already exists
bool edgeExists(int from, int to) {
    // go through all links of the device 'from'
    for (Edge* e = adj[from]; e != NULL; e = e->next)
        // if one of them goes to 'to', the link exists
        if (e->to == to) return true;
    // the link was not found
    return false;
}
// Function to get the difficulty of a link (-1 if there is no link)
// returns the difficulty of a link, or -1 if the link does not exist
int getEdgeCost(int from, int to) {
    // go through all links of the device 'from'
    for (Edge* e = adj[from]; e != NULL; e = e->next)
        // if one of them goes to 'to', return its difficulty
        if (e->to == to) return e->cost;
    // -1 means "no link"
    return -1;
}
// Function to add a link at the end of the adjacency list of a device
// adds a link at the end of the list of the device 'from' (no screen output, no undo record)
void addEdgeRaw(int from, int to, int cost) {
    // do nothing if a device does not exist or the link already exists
    if (devById[from] == NULL || devById[to] == NULL || edgeExists(from, to)) return;
    // create the new link
    Edge* e = new Edge;
    // store the target device
    e->to = to;
    // store the difficulty
    e->cost = cost;
    // the new link is the last one, so it points to nothing
    e->next = NULL;
    // if the device has no links yet
    if (adj[from] == NULL) {
        // the new link becomes the first one
        adj[from] = e;
    // otherwise go to the end of the list
    } else {
        // t starts at the first link
        Edge* t = adj[from];
        // move t forward until it is the last link
        while (t->next != NULL) t = t->next;
        // connect the new link after the last one
        t->next = e;
    }
}
// Function to remove a link from the adjacency list
// removes a link and returns true if it was found
bool removeEdgeRaw(int from, int to) {
    // prev follows one link behind e, so the list can be reconnected
    Edge* prev = NULL;
    // go through the links of the device 'from'
    for (Edge* e = adj[from]; e != NULL; prev = e, e = e->next) {
        // if this is the link to remove
        if (e->to == to) {
            // if it is the first link, the head moves to the next link
            if (prev == NULL) adj[from] = e->next;
            // otherwise the previous link skips it
            else prev->next = e->next;
            // free the memory of the link
            delete e;
            // the link was removed
            return true;
        }
    }
    // the link was not found
    return false;
}
// counts all links of the whole graph
int countLinks() {
    // n counts the links
    int n = 0;
    // go through every device
    for (int i = 0; i < MAX_DEVICES; i++)
        // count every link of that device
        for (Edge* e = adj[i]; e != NULL; e = e->next) n++;
    // return the total
    return n;
}
// counts how many links come INTO a device
int inDegree(int id) {
    // n counts the links
    int n = 0;
    // go through every device
    for (int i = 0; i < MAX_DEVICES; i++)
        // go through all links of that device
        for (Edge* e = adj[i]; e != NULL; e = e->next)
            // if the link goes to 'id', count it
            if (e->to == id) n++;
    // return the total
    return n;
}
// counts how many links go OUT of a device
int outDegree(int id) {
    // n counts the links
    int n = 0;
    // count every link in the list of the device
    for (Edge* e = adj[id]; e != NULL; e = e->next) n++;
    // return the total
    return n;
}
// Function to save every link that touches a device (needed to undo a device deletion)
// saves every link that comes from or goes to a device in the arrays lf (from), lt (to) and lc (cost)
int graphCollectLinksOf(int id, int lf[], int lt[], int lc[], int maxn) {
    // n counts the saved links
    int n = 0;
    // go through every device
    for (int i = 0; i < MAX_DEVICES; i++) {
        // go through all links of that device
        for (Edge* e = adj[i]; e != NULL; e = e->next) {
            // save the link if it starts or ends at 'id' and the arrays are not full
            if ((i == id || e->to == id) && n < maxn) {
                // save the starting device
                lf[n] = i;
                // save the end device
                lt[n] = e->to;
                // save the difficulty
                lc[n] = e->cost;
                // one more saved link
                n++;
            }
        }
    }
    // return the number of saved links
    return n;
}
// Function to remove every link that touches a device
// removes every link that comes from or goes to a device
void graphRemoveLinksOf(int id) {
    // remove all links that leave the device (the first link is removed again and again)
    while (adj[id] != NULL) removeEdgeRaw(id, adj[id]->to);
    // go through every device
    for (int i = 0; i < MAX_DEVICES; i++)
        // remove the link from that device to 'id' if it exists
        if (edgeExists(i, id)) removeEdgeRaw(i, id);
}
// ---- CIRCULAR QUEUE (array based) : used by BFS ----
// circular queue stored in an array; the first and the last place are joined like a circle
struct CircularQueue {
    // array that holds the device IDs
    int data[MAX_DEVICES];
    // front = position of the first item, rear = position of the last item, count = number of items
    int front, rear, count;
    // constructor: starts empty
    CircularQueue() : front(0), rear(-1), count(0) {}
    // returns true when the queue is empty
    bool isEmpty() const { return count == 0; }
    // returns true when the queue is full
    bool isFull() const { return count == MAX_DEVICES; }
    // adds an item at the rear
    void enqueue(int x) {
        // move rear forward; % goes back to 0 at the end of the array
        rear = (rear + 1) % MAX_DEVICES;     // the rear wraps around the array
        // store the device ID
        data[rear] = x;
        // one more item
        count++;
    }
    // removes the item at the front and returns it
    int dequeue() {
        // save the first item
        int x = data[front];
        // move front forward; % goes back to 0 at the end of the array
        front = (front + 1) % MAX_DEVICES;   // the front wraps around the array
        // one item less
        count--;
        // return the saved item
        return x;
    }
    // returns the queue as text, for example [Router, Server]
    string toString() const {
        // start the text with [
        string s = "[";
        // go through all items from the front
        for (int i = 0; i < count; i++) {
            // put a comma between the names
            if (i > 0) s += ", ";
            // add the name of the device (% handles the wrap-around)
            s += devById[data[(front + i) % MAX_DEVICES]]->name;
        }
        // close the text with ] and return it
        return s + "]";
    }
};
// ---- NETWORK CONNECTIONS AND MAP ----
// width of the columns: No., From, To, Difficulty, Level
const int CONN_W[5] = {4, 16, 16, 10, 8};
// Function to display all connections in a table
// prints all links in a table
void showConnectionsTable() {
    // no links yet, so nothing to show
    if (countLinks() == 0) { msgInfo("There are no connections yet."); return; }
    // print the table heading
    tableHeader(Row().add("No.").add("From").add("To").add("Difficulty").add("Level"), CONN_W);
    // n numbers the rows
    int n = 0;
    // go through all devices from the head
    for (Device* d = devHead; d != NULL; d = d->next) {
        // go through all links of the device
        for (Edge* e = adj[d->id]; e != NULL; e = e->next) {
            // next row number
            n++;
            // level text: difficulty 1-3 is EASY, 4-6 is MEDIUM, 7-10 is HARD
            string level = (e->cost <= 3) ? "EASY" : (e->cost <= 6 ? "MEDIUM" : "HARD");
            // print the row: number, from, to, difficulty and level (coloured by difficulty)
            tableRow(Row().add(itos(n)).add(d->name).add(devById[e->to]->name)
                     .add(itos(e->cost), costColor(e->cost)).add(level, costColor(e->cost)), CONN_W);
        }
    }
    // print the bottom border
    tableLine(CONN_W, 5);
    // explain the difficulty numbers
    cout << "\n  Difficulty: 1 = easy for the attacker, 10 = hard for the attacker.\n";
}
// Function to display the network map as adjacency lists
// prints every device with the list of its links (adjacency list view)
void showNetworkMap() {
    // no devices, so nothing to show
    if (devCount == 0) { msgInfo("No devices yet."); return; }
    // yellow colour for the heading
    setColor(COL_YELLOW);
    // print the explanation line
    cout << "  Device  ->  Neighbor(difficulty)  ->  ...  ->  NULL\n\n";
    // back to normal colour
    setColor(COL_DEFAULT);
    // go through all devices from the head
    for (Device* d = devHead; d != NULL; d = d->next) {
        // two spaces at the start of the line
        cout << "  ";
        // print the device name in white (padded to 14 characters)
        setColor(COL_WHITE); cout << padRight(d->name, 14); setColor(COL_DEFAULT);
        // print the arrow to the first link
        cout << " -> ";
        // go through all links of the device
        for (Edge* e = adj[d->id]; e != NULL; e = e->next) {
            // print the name of the neighbour and the opening bracket
            cout << devById[e->to]->name << "(";
            // print the difficulty with its colour
            setColor(costColor(e->cost)); cout << e->cost; setColor(COL_DEFAULT);
            // print the closing bracket and the arrow to the next link
            cout << ") -> ";
        }
        // the end of the list is shown with NULL
        cout << "NULL\n";
    }
    // show how many devices and how many connections there are
    cout << "\n  Devices: " << devCount << "    Connections: " << countLinks() << "\n";
}
// Function to add a connection between two devices
// adds a one-way connection between two devices
void addLinkUI() {
    // print the heading
    printSub("Add connection");
    // a connection needs two devices
    if (devCount < 2) { msgErr("You need at least 2 devices to add a connection."); return; }
    // show the devices so the user can see the IDs
    showDevicesTable();
    // go to the next line
    cout << "\n";
    // ask for the starting device of the connection
    int from = chooseDevice("Connect FROM device ID", -1);
    // the user pressed Enter, so cancel
    if (from < 0) return;
    // ask for the end device (it must be different from the starting device)
    int to = chooseDevice("Connect TO device ID", from);
    // the user pressed Enter, so cancel
    if (to < 0) return;
    // the same connection cannot be added twice
    if (edgeExists(from, to)) { msgErr("This connection already exists."); return; }
    // read the difficulty from 1 to 10
    int cost = readInt("  Difficulty (1 - 10)   : ", 1, 10);
    // add the connection to the graph
    addEdgeRaw(from, to, cost);
    // prepare an undo record for this change
    Action a;
    // the action is "add link"
    a.kind = ACT_ADD_LINK;
    // save the starting device, the end device and the difficulty
    a.from = from; a.to = to; a.cost = cost;
    // text for the history list
    a.text = "Add connection " + devById[from]->name + " -> " + devById[to]->name + " (" + itos(cost) + ")";
    // save the action in the undo history
    historyRecord(a);
    // go to the next line
    cout << "\n";
    // print a green label
    printTag("NETWORK TOPOLOGY UPDATED", COL_GREEN);
    // show the new connection
    cout << devById[from]->name << " -> " << devById[to]->name << " (difficulty " << cost << ")\n";
    // show the success message
    msgOk("Connection added successfully!");
}
// Function to remove a connection between two devices
// removes a connection between two devices
void removeLinkUI() {
    // print the heading
    printSub("Remove connection");
    // no connections, so nothing to remove
    if (countLinks() == 0) { msgErr("There are no connections to remove."); return; }
    // show the connections so the user can see them
    showConnectionsTable();
    // go to the next line
    cout << "\n";
    // ask for the starting device of the connection
    int from = chooseDevice("Connection FROM ID", -1);
    // the user pressed Enter, so cancel
    if (from < 0) return;
    // ask for the end device (it must be different from the starting device)
    int to = chooseDevice("Connection TO ID", from);
    // the user pressed Enter, so cancel
    if (to < 0) return;
    // get the difficulty of the connection; it is saved for undo (-1 means no connection)
    int cost = getEdgeCost(from, to);
    // there is no connection between these two devices
    if (cost < 0) { msgErr("There is no connection between these devices."); return; }
    // remove the connection from the graph
    removeEdgeRaw(from, to);
    // prepare an undo record for this change
    Action a;
    // the action is "delete link"
    a.kind = ACT_DEL_LINK;
    // save the starting device, the end device and the difficulty
    a.from = from; a.to = to; a.cost = cost;
    // text for the history list
    a.text = "Remove connection " + devById[from]->name + " -> " + devById[to]->name + " (" + itos(cost) + ")";
    // save the action in the undo history
    historyRecord(a);
    // go to the next line
    cout << "\n";
    // print a green label
    printTag("NETWORK TOPOLOGY UPDATED", COL_GREEN);
    // tell the user that the connection is removed
    cout << "connection removed\n";
    // show the success message
    msgOk("Connection removed successfully!");
}
// ---- Function to perform Breadth First Search (BFS): ----
//  which devices can a compromised device reach?
// BFS visits the devices level by level, so it shows how far an attacker can spread from one device
void reachabilityUI() {
    // print the heading
    printSub("Reachability from a compromised device (BFS)");
    // at least 2 devices are needed
    if (devCount < 2) { msgErr("You need at least 2 devices."); return; }
    // without connections nothing can be reached
    if (countLinks() == 0) { msgErr("There are no connections in the network. Add connections first."); return; }
    // show the devices so the user can see the IDs
    showDevicesTable();
    // go to the next line
    cout << "\n";
    // ask which device is compromised (the start of the BFS)
    int src = chooseDevice("Compromised device ID", -1);
    // the user pressed Enter, so cancel
    if (src < 0) return;
    // level[i] = number of steps from the start to device i (-1 = not reached)
    int level[MAX_DEVICES];
    // seen[i] = true when device i was already found
    bool seen[MAX_DEVICES];
    // set the starting values for every device
    for (int i = 0; i < MAX_DEVICES; i++) { level[i] = -1; seen[i] = false; }
    // q is the circular queue of the BFS
    CircularQueue q;
    // the start device is found
    seen[src] = true;
    // the start device has level 0
    level[src] = 0;
    // put the start device in the queue
    q.enqueue(src);
    // go to the next line
    cout << "\n";
    // print a yellow label
    printTag("ANALYZING REACHABILITY", COL_YELLOW);
    // go to the next line
    cout << "\n\n";
    // print the first step (the start device)
    stepHeader(0, "START", COL_CYAN, devById[src]->name, "compromised device (level 0)");
    // show the queue
    stepField("Queue", q.toString());
    // empty line between the steps
    cout << "\n";
    // maxLevel = the biggest level that was reached
    int maxLevel = 0;
    // step counts the steps for the screen
    int step = 0;
    // repeat until the queue is empty
    while (!q.isEmpty()) {
        // take the first device out of the queue
        int u = q.dequeue();
        // count the step
        step++;
        // print the step with the level of the device
        stepHeader(step, "DEQUEUE", COL_YELLOW, devById[u]->name, "level " + itos(level[u]));
        // a device without links is a dead end
        if (adj[u] == NULL) stepField("Neighbors", "none (dead end)", COL_GREY);
        // go through all links of the device
        for (Edge* e = adj[u]; e != NULL; e = e->next) {
            // if the neighbour was not found yet
            if (!seen[e->to]) {
                // mark it as found
                seen[e->to] = true;
                // its level is the level of the current device + 1
                level[e->to] = level[u] + 1;
                // remember the biggest level
                if (level[e->to] > maxLevel) maxLevel = level[e->to];
                // put the neighbour at the rear of the queue
                q.enqueue(e->to);
                // print the new device that was added to the queue
                stepField("ENQUEUE", devById[e->to]->name + "  (level " + itos(level[e->to]) + ")", COL_GREEN);
            // the neighbour was found before
            } else {
                // print that it is skipped
                stepField("SKIP", devById[e->to]->name + "  (already visited)", COL_GREY);
            }
        }
        // show the queue after this step
        stepField("Queue", q.toString());
        // empty line between the steps
        cout << "\n";
    }
    // print the heading of the result
    printSub("BFS result");
    // width of the columns: Level, Devices reached, Count
    const int w[3] = {7, 44, 7};
    // print the table heading
    tableHeader(Row().add("Level").add("Devices reached").add("Count"), w);
    // reached counts all the devices that can be reached
    int reached = 0;
    // go through every level from 1 to maxLevel
    for (int L = 1; L <= maxLevel; L++) {
        // list will hold the names of the devices of this level
        string list;
        // cnt counts the devices of this level
        int cnt = 0;
        // go through all devices
        for (Device* d = devHead; d != NULL; d = d->next) {
            // if the device has this level
            if (level[d->id] == L) {
                // put a comma between the names
                if (cnt > 0) list += ", ";
                // add the name of the device
                list += d->name;
                // count the device
                cnt++;
            }
        }
        // add the devices of this level to the total
        reached += cnt;
        // print one row for this level
        tableRow(Row().add(itos(L)).add(list, COL_YELLOW).add(itos(cnt)), w);
    }
    // safe will hold the names of the devices that cannot be reached
    string safe;
    // safeCount counts these devices
    int safeCount = 0;
    // go through all devices
    for (Device* d = devHead; d != NULL; d = d->next) {
        // a device that was never found cannot be reached
        if (!seen[d->id]) {
            // put a comma between the names
            if (safeCount > 0) safe += ", ";
            // add the name of the device
            safe += d->name;
            // count the device
            safeCount++;
        }
    }
    // if there are devices that cannot be reached, print them in a green row
    if (safeCount > 0) tableRow(Row().add("-").add(safe, COL_GREEN).add(itos(safeCount)), w);
    // print the bottom border
    tableLine(w, 3);
    // go to the next line
    cout << "\n";
    // tell the user if no device can be reached
    if (reached == 0) msgInfo(devById[src]->name + " cannot reach any other device.");
    // otherwise tell how many devices can be reached
    else msgWarn(devById[src]->name + " can reach " + itos(reached) + " other device(s).");
    // explain the green row
    if (safeCount > 0) cout << "  (green row = devices that cannot be reached)\n";
}
// ---- UNDO / REDO (deque of actions) ----
// Function to apply an action again (used by redo)
// does the action again (used by redo)
void applyForward(const Action& a) {
    // do what the kind of the action says
    switch (a.kind) {
        // add device: add it again
        case ACT_ADD_DEV: addDeviceRaw(a.id, a.after); break;
        // delete device: remove its links and then the device
        case ACT_DEL_DEV: graphRemoveLinksOf(a.id); deleteDeviceRaw(a.id); break;
        // update device: set the new data again
        case ACT_UPD_DEV: updateDeviceRaw(a.id, a.after); break;
        // add link: add the link again
        case ACT_ADD_LINK: addEdgeRaw(a.from, a.to, a.cost); break;
        // delete link: remove the link again
        case ACT_DEL_LINK: removeEdgeRaw(a.from, a.to); break;
    }
}
// Function to reverse an action (used by undo)
// does the opposite of the action (used by undo)
void applyBackward(const Action& a) {
    // do the opposite of what the kind of the action says
    switch (a.kind) {
        // add device: remove the device that was added
        case ACT_ADD_DEV: graphRemoveLinksOf(a.id); deleteDeviceRaw(a.id); break;
        // delete device: bring the device back, then its links
        case ACT_DEL_DEV:
            // add the device again with its old data
            addDeviceRaw(a.id, a.before);
            // add all the links that were saved when the device was deleted
            for (int i = 0; i < a.nLinks; i++) addEdgeRaw(a.lf[i], a.lt[i], a.lc[i]);
            // leave this case
            break;
        // update device: put the old data back
        case ACT_UPD_DEV: updateDeviceRaw(a.id, a.before); break;
        // add link: remove the link
        case ACT_ADD_LINK: removeEdgeRaw(a.from, a.to); break;
        // delete link: add the link again
        case ACT_DEL_LINK: addEdgeRaw(a.from, a.to, a.cost); break;
    }
}
// Function to undo the last change
// takes back the last change
void undoUI() {
    // print the heading
    printSub("Undo last change");
    // nothing to undo when the history is empty
    if (undoDeque.isEmpty()) { msgInfo("Nothing to undo."); return; }
    // take the newest action out of the undo history
    Action a = undoDeque.deleteBack();
    // do the opposite of that action
    applyBackward(a);
    // save it in the redo history, so it can be done again
    redoDeque.insertBack(a);
    // print a green label
    printTag("NETWORK TOPOLOGY UPDATED", COL_GREEN);
    // go to the next line
    cout << "\n";
    // show what was undone
    msgOk("Undone: " + a.text);
}
// Function to redo the last undone change
// does the last undone change again
void redoUI() {
    // print the heading
    printSub("Redo");
    // nothing to redo when the redo history is empty
    if (redoDeque.isEmpty()) { msgInfo("Nothing to redo."); return; }
    // take the newest action out of the redo history
    Action a = redoDeque.deleteBack();
    // do the action again
    applyForward(a);
    // save it in the undo history again
    undoDeque.insertBack(a);
    // print a green label
    printTag("NETWORK TOPOLOGY UPDATED", COL_GREEN);
    // go to the next line
    cout << "\n";
    // show what was redone
    msgOk("Redone: " + a.text);
}
// Function to show the undo and redo history
// shows the undo history and the redo history as tables
void showHistoryUI() {
    // width of the columns: No., Action, Status
    const int w[3] = {4, 52, 14};
    // print the heading of the undo history
    printSub("Undo history (oldest at the front, newest at the back)");
    // if there are no actions
    if (undoDeque.isEmpty()) {
        // tell the user that the undo history is empty
        msgInfo("The undo history is empty.");
    } else {
        // print the table heading
        tableHeader(Row().add("No.").add("Action").add("Status"), w);
        // go through the actions from the oldest to the newest
        for (int i = 0; i < undoDeque.size(); i++) {
            // the newest action is the next one to undo
            bool next = (i == undoDeque.size() - 1);
            // print a row with the action text; mark the next undo
            tableRow(Row().add(itos(i + 1)).add(undoDeque.at(i).text).add(next ? "<- NEXT UNDO" : "", COL_GREEN), w);
        }
        // print the bottom border
        tableLine(w, 3);
    }
    // print the heading of the redo history
    printSub("Redo history");
    // if there are no actions
    if (redoDeque.isEmpty()) {
        // tell the user that the redo history is empty
        msgInfo("The redo history is empty.");
    } else {
        // print the table heading
        tableHeader(Row().add("No.").add("Action").add("Status"), w);
        // go through the actions from the oldest to the newest
        for (int i = 0; i < redoDeque.size(); i++) {
            // the newest action is the next one to redo
            bool next = (i == redoDeque.size() - 1);
            // print a row with the action text; mark the next redo
            tableRow(Row().add(itos(i + 1)).add(redoDeque.at(i).text).add(next ? "<- NEXT REDO" : "", COL_GREEN), w);
        }
        // print the bottom border
        tableLine(w, 3);
    }
}
// ---- MERGE SORT : sorted device report ----
// the sort option the user chose for the report
int reportKey = 1;   // 1 = name, 2 = risk (high first), 3 = IP address
// Function to decide which of two devices comes first in the report
// returns true if device a must come before device b in the report
bool comesBefore(int a, int b) {
    // x = device a
    Device* x = devById[a];
    // y = device b
    Device* y = devById[b];
    // sort by name: the smaller name (A to Z, small letters) comes first
    if (reportKey == 1) return toLower(x->name) < toLower(y->name);
    // sort by risk: the bigger risk comes first
    if (reportKey == 2) return x->risk > y->risk;
    // sort by IP address: the smaller IP key comes first
    return x->ipKey < y->ipKey;
}
// Function to sort the devices with Merge Sort (recursion)
// merge sort: split the array in two halves, sort each half, then merge them (arr = device IDs, tmp = helper array)
void mergeSort(int arr[], int tmp[], int lo, int hi) {
    // an array with 0 or 1 items is already sorted
    if (lo >= hi) return;
    // find the middle position
    int mid = (lo + hi) / 2;
    mergeSort(arr, tmp, lo, mid);          // sort the left half
    mergeSort(arr, tmp, mid + 1, hi);      // sort the right half
    int i = lo, j = mid + 1, k = lo;       // merge the two sorted halves
    // repeat while both halves still have items
    while (i <= mid && j <= hi) {
        // if the item of the right half must come first, copy it to tmp
        if (comesBefore(arr[j], arr[i])) tmp[k++] = arr[j++];
        // otherwise copy the item of the left half to tmp
        else tmp[k++] = arr[i++];
    }
    // copy the rest of the left half (if any)
    while (i <= mid) tmp[k++] = arr[i++];
    // copy the rest of the right half (if any)
    while (j <= hi) tmp[k++] = arr[j++];
    // copy the sorted items from tmp back to arr
    for (int t = lo; t <= hi; t++) arr[t] = tmp[t];
}
// Function to generate the sorted device report
// asks for the sort option, sorts the devices and prints the report
void reportUI() {
    // print the heading
    printSub("Sorted device report (merge sort)");
    // no devices, so there is no report
    if (devCount == 0) { msgInfo("No devices yet."); return; }
    // show the sort options
    cout << "  Sort the report by:\n";
    // print the three choices
    cout << "    1 = Device name (A to Z)\n    2 = Risk score (highest first)\n    3 = IP address\n\n";
    // read the choice
    reportKey = readInt("  Select an option : ", 1, 3);
    // arr holds the device IDs; tmp is the helper array for the merge sort
    int arr[MAX_DEVICES], tmp[MAX_DEVICES];
    // n counts the devices
    int n = 0;
    // copy the ID of every device into the array
    for (Device* d = devHead; d != NULL; d = d->next) arr[n++] = d->id;
    // sort the array with merge sort
    mergeSort(arr, tmp, 0, n - 1);
    // go to the next line
    cout << "\n";
    // width of the columns: No., Device, IP Address, Type, Risk, Out, In
    const int w[7] = {4, 12, 15, 11, 5, 4, 4};
    // print the table heading
    tableHeader(Row().add("No.").add("Device").add("IP Address").add("Type").add("Risk").add("Out").add("In"), w);
    // go through the sorted devices
    for (int i = 0; i < n; i++) {
        // find the device from its ID
        Device* d = devById[arr[i]];
        // print the row: number, name, IP, type, risk (coloured), out-degree and in-degree
        tableRow(Row().add(itos(i + 1)).add(d->name).add(d->ip).add(d->type)
                 .add(itos(d->risk), riskColor(d->risk)).add(itos(outDegree(d->id))).add(itos(inDegree(d->id))), w);
    }
    // print the bottom border
    tableLine(w, 7);
    // explain the Out and In columns
    cout << "\n  Out = connections leaving the device, In = connections entering it.\n";
    // show the total devices and the total connections
    cout << "  Total devices: " << n << "    Total connections: " << countLinks() << "\n";
}
// ---- MODULE 2 MENU ----
// the menu of Module 2 (topology, undo and reports)
void module2Menu() {
    // repeat until the user chooses to go back
    while (true) {
        // clear the screen
        clearScreen();
        // print the title of the module
        printTitle("MODULE 2 : NETWORK TOPOLOGY, UNDO AND REPORTS", COL_CYAN);
        // go to the next line
        cout << "\n";
        // magenta sub-heading for the first group of options
        setColor(COL_MAGENTA); cout << "  NETWORK TOPOLOGY\n"; setColor(COL_DEFAULT);
        // option 1
        menuItem("1", "Add connection");
        // option 2
        menuItem("2", "Remove connection");
        // option 3
        menuItem("3", "Display network connections (table)");
        // option 4
        menuItem("4", "Display network map (adjacency lists)");
        // option 5
        menuItem("5", "Reachable devices from a compromised device (BFS)");
        // go to the next line
        cout << "\n";
        // magenta sub-heading for the second group of options
        setColor(COL_MAGENTA); cout << "  UNDO, REDO AND REPORTS\n"; setColor(COL_DEFAULT);
        // option 6
        menuItem("6", "Undo last change");
        // option 7
        menuItem("7", "Redo");
        // option 8
        menuItem("8", "Show undo / redo history (deque)");
        // option 9
        menuItem("9", "Sorted device report (merge sort)");
        // go to the next line
        cout << "\n";
        // option 0 goes back to the main menu
        menuItem("0", "BACK TO MAIN MENU");
        // go to the next line
        cout << "\n";
        // read the choice (0 to 9)
        int c = readInt("  Select an option : ", 0, 9);
        // 0 leaves this menu and goes back to the main menu
        if (c == 0) return;
        // clear the screen again
        clearScreen();
        // print the title again
        printTitle("MODULE 2 : NETWORK TOPOLOGY, UNDO AND REPORTS", COL_CYAN);
        // call the function that belongs to the chosen option
        switch (c) {
            // add a connection
            case 1: addLinkUI(); break;
            // remove a connection
            case 2: removeLinkUI(); break;
            // show the connections table
            case 3: printSub("Network connections"); showConnectionsTable(); break;
            // show the network map
            case 4: printSub("Network map"); showNetworkMap(); break;
            // BFS reachability
            case 5: reachabilityUI(); break;
            // undo
            case 6: undoUI(); break;
            // redo
            case 7: redoUI(); break;
            // show the undo and redo history
            case 8: showHistoryUI(); break;
            // sorted device report
            case 9: reportUI(); break;
        }
        // wait for Enter, then show the menu again
        pauseScreen();
    }
}
// ==================================================
// MODULE 3: ATTACK PATH ANALYSIS
// DEVELOPED BY: OMAIMA ZEESHAN
// ==================================================
// Data structures : stack, min-heap, graph (from Module 2),
//                   singly linked list (saved attack scenarios, CRUD)
// Algorithms      : recursive DFS with backtracking, Dijkstra's algorithm
// HOW THIS MODULE WORKS (simple summary):
//  1. The user chooses an ENTRY POINT (where the attacker starts) and a TARGET (what the attacker wants).
//  2. DFS (recursive, with backtracking) finds ALL possible attack paths between the two devices.
//  3. Dijkstra's algorithm finds the EASIEST path (lowest total cost = lowest difficulty for the attacker).
//  4. Scenarios (entry point + target + note) can be saved in a linked list and managed with CRUD.
// ---- STACK (array based) : holds the attack path being explored ----
// A stack works like a pile of plates: the LAST item added is the FIRST one removed (LIFO).
// Here it stores the attack path that is being explored right now.
struct Stack {
    // array that stores the device IDs here size 21
    int data[MAX_DEVICES + 1];
    // index of the top item (-1 means the stack is empty)
    int top;
    // constructor: a new stack starts empty
    Stack() : top(-1) {}
    // push: move 'top' up by 1, then store the device ID at that place
    void push(int x) { data[++top] = x; }
    // pop: return the top item, then move 'top' down by 1
    int pop() { return data[top--]; }
    // returns true when the stack has no items
    bool isEmpty() const { return top < 0; }
    // number of items in the stack (index starts at 0, so size = top + 1)
    int size() const { return top + 1; }
    // stack content as text, bottom to top: Internet -> Firewall -> ...
    string toString(const string& arrow) const {
        // s will hold the final text
        string s;
        // go from the bottom of the stack (index 0) to the top
        for (int i = 0; i <= top; i++) {
            // put the arrow between the names, but not before the first name
            if (i > 0) s += arrow;
            // use the ID to find the device, then add its name to the text
            s += devById[data[i]]->name;
        }
        // give back the finished text
        return s;
    }
};
// ---- MIN-HEAP (array based) : used by Dijkstra. Smallest distance on top. ----
// maximum number of entries that the heap can hold
const int HEAP_CAP = 500;
// one heap entry = a distance and the device (node) it belongs to
struct HeapNode {
    int dist;
    int node;
};
// Min-heap stored in an array. The SMALLEST distance is always at a[0] (the top).
// Index rules for the item at position i:
//   parent = (i - 1) / 2      left child = 2 * i + 1      right child = 2 * i + 2
struct MinHeap {
    // array that holds the heap entries
    HeapNode a[HEAP_CAP];
    // how many entries are in the heap now
    int size;
    // constructor: a new heap starts empty
    MinHeap() : size(0) {}
    // returns true when the heap has no entries
    bool isEmpty() const { return size == 0; }
    // swap two entries of the heap (t is a temporary box)
    void swapNodes(int i, int j) {
        HeapNode t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
    
	// Function to insert into the min-heap (bubble up)
    // insert: add a new entry at the end, then move it UP until the heap rule is correct
    void insert(int d, int n) {
        // store the distance in the first free place (the end of the array)
        a[size].dist = d;
        // store the device ID in the same place
        a[size].node = n;
        // i = position of the new entry; then the heap size grows by 1
        int i = size++;
        // while the entry is not at the top and its parent is BIGGER, it is in the wrong place
        while (i > 0 && a[(i - 1) / 2].dist > a[i].dist) {
            // swap it with its parent
            swapNodes(i, (i - 1) / 2);
            // move up to the parent's position and check again
            i = (i - 1) / 2;
        }
    }
    // Function to remove the smallest distance from the min-heap (bubble down)
    // extractMin: remove and return the smallest entry, then fix the heap by moving down (bubble down)
    HeapNode extractMin() {
        // the smallest entry is always at index 0, so save it to return later
        HeapNode top = a[0];
        // shrink the heap by 1 and move the last entry to the top
        a[0] = a[--size];
        // start fixing from the top
        int i = 0;
        // keep going until the entry is in the correct place
        while (true) {
            // l = left child, r = right child, smallest = assume the current entry is the smallest
            int l = 2 * i + 1, r = 2 * i + 2, smallest = i;
            // if the left child exists and is smaller, it becomes the smallest
            if (l < size && a[l].dist < a[smallest].dist) smallest = l;
            // if the right child exists and is smaller, it becomes the smallest
            if (r < size && a[r].dist < a[smallest].dist) smallest = r;
            // the current entry is already the smallest, so the heap is correct - stop
            if (smallest == i) break;
            // otherwise swap it with the smaller child
            swapNodes(i, smallest);
            // move down to that child's position and check again
            i = smallest;
        }
        // return the smallest entry that was saved at the start
        return top;
    }
    // returns the heap as text like [(0,Internet), (3,Firewall)] - used in step-by-step mode
    string toString() const {
        // start with an opening bracket
        string s = "[";
        // go through all entries of the heap
        for (int i = 0; i < size; i++) {
            // put a comma between the entries
            if (i > 0) s += ", ";
            // add each entry as (distance, device name)
            s += "(" + itos(a[i].dist) + "," + devById[a[i].node]->name + ")";
        }
        // close the bracket and return the text
        return s + "]";
    }
};
// ---- END POINTS chosen by the user (attacker entry point and target) ----
// ID of the device where the attacker starts (-1 means not chosen yet)
int attackSrc = -1;
// ID of the device that the attacker wants to reach (-1 means not chosen yet)
int attackDst = -1;
// checks that both devices are chosen and still exist (they may have been deleted)
bool endpointsValid() {
    return attackSrc >= 0 && attackDst >= 0 && devById[attackSrc] != NULL && devById[attackDst] != NULL;
}
// Function to let the user choose the entry point and the target device
bool chooseEndpoints() {
    // an attack path needs at least 2 devices, otherwise show an error
    if (devCount < 2) { msgErr("You need at least 2 devices. Add devices or load the demo network."); return false; }
    // show the device list so the user can see the IDs
    showDevicesTable();
    cout << "\n";
    // ask for the entry point (-1 = no device is excluded)
    int s = chooseDevice("Entry point device ID", -1);
    // the user cancelled, so stop
    if (s < 0) return false;
    // ask for the target (passing s stops the user from choosing the same device again)
    int t = chooseDevice("Target device ID", s);
    // the user cancelled, so stop
    if (t < 0) return false;
    // save both choices in the global variables
    attackSrc = s;
    attackDst = t;
    // tell the caller that the choice was successful
    return true;
}
// Function to make sure an entry point and a target are selected
bool ensureEndpoints(bool skipAsk = false) {
    // if the devices were already chosen earlier...
    if (endpointsValid()) {
        // ...and we do not need to ask again (used when running a saved scenario), just continue
        if (skipAsk) return true;
        // show the current entry point and target
        printField("Entry point", devById[attackSrc]->name, COL_YELLOW);
        printField("Target", devById[attackDst]->name, COL_YELLOW);
        cout << "\n";
        // ask the user: if yes, keep the same devices
        if (readYesNo("  Use these? (y/n) : ")) return true;
        cout << "\n";
    }
    // nothing was chosen yet (or the user said no), so ask for new devices
    return chooseEndpoints();
}
// ---- PART 1 : ALL ATTACK PATHS (recursive DFS + backtracking) ----
//  Finds all SIMPLE paths (no device is visited twice in one path).
const int MAX_STORE = 100;     // paths kept for display
const int PATH_CAP = 5000;     // safety limit on the number of paths counted
// dfsVisited[i] = true when device i is already inside the current path (stops loops)
bool dfsVisited[MAX_DEVICES];
// the stack that holds the path being explored now
Stack dfsPath;
int dfsTotal = 0;                       // number of paths found
int dfsPass[MAX_DEVICES];               // how many paths pass through each device
// becomes true if the search stopped because it reached PATH_CAP
bool dfsCapped = false;
// true = print every push / pop step (step-by-step mode)
bool dfsVerbose = false;
// step number used when printing the steps
int dfsStep = 0;
// how many paths are saved so far (at most MAX_STORE)
int dfsStored = 0;
// length (number of devices) of each saved path
int dfsStoreLen[MAX_STORE];
// total cost of each saved path
int dfsStoreCost[MAX_STORE];
// device IDs of each saved path: row = path number, column = position in the path
int dfsStoreNodes[MAX_STORE][MAX_DEVICES];
// Function to print the next devices that the DFS can still visit
string dfsNextOptions(int u) {
    // s will hold the list of next devices as text
    string s;
    // go through every link (edge) of device u
    for (Edge* e = adj[u]; e != NULL; e = e->next) {
        // only show neighbours that are not already in the current path
        if (!dfsVisited[e->to]) {
            // put a comma between the names
            if (!s.empty()) s += ", ";
            // add the neighbour's name and the link cost, for example Firewall(3)
            s += devById[e->to]->name + "(" + itos(e->cost) + ")";
        }
    }
    // if nothing is left it is a dead end (or the target), otherwise return the list
    return s.empty() ? "none (dead end or target reached)" : s;
}
// Function to perform Depth First Search with recursion and backtracking
// DFS goes as deep as possible along one route. When it reaches the target or a dead end,
// it BACKTRACKS (steps back) and tries another route. The function calls itself (recursion).
// u = current device, dst = target device, cost = total cost of the path so far
void dfsVisit(int u, int dst, int cost) {
    dfsVisited[u] = true;               // mark the device as visited in this path
    dfsPath.push(u);                    // step forward: push the device on the stack
    // step-by-step mode only: print the PUSH step, the stack, the visited devices and the next options
    if (dfsVerbose) {
        dfsStep++;
        stepHeader(dfsStep, "PUSH", COL_GREEN, devById[u]->name, "total cost so far: " + itos(cost));
        stepField("Stack", dfsPath.toString(" -> "));
        stepField("Visited", dfsPath.toString(", "));
        stepField("Next", dfsNextOptions(u));
    }
    if (u == dst) {                     // base case: reached the target
        // one more attack path found
        dfsTotal++;
        // for every device on this path, add 1 to its 'paths passing through' counter
        for (int i = 0; i <= dfsPath.top; i++) dfsPass[dfsPath.data[i]]++;
        // save the path only if there is still space (fewer than MAX_STORE saved)
        if (dfsStored < MAX_STORE) {
            // save the path length
            dfsStoreLen[dfsStored] = dfsPath.size();
            // save the total cost of the path
            dfsStoreCost[dfsStored] = cost;
            // copy every device ID from the stack into the saved table
            for (int i = 0; i <= dfsPath.top; i++) dfsStoreNodes[dfsStored][i] = dfsPath.data[i];
            // move to the next free row
            dfsStored++;
        }
        // step-by-step mode only: print a red banner that says a path was found
        if (dfsVerbose) {
            stepBanner("ATTACK PATH " + itos(dfsTotal) + " FOUND  (total cost " + itos(cost) + ")", COL_RED);
            cout << "\n";
        }
    } else {
        // not at the target yet, so look at the neighbours (blank line only for neat printing)
        if (dfsVerbose) cout << "\n";
        // go through every neighbour of the current device
        for (Edge* e = adj[u]; e != NULL; e = e->next) {
            // safety limit: stop if PATH_CAP paths were already found
            if (dfsTotal >= PATH_CAP) { dfsCapped = true; break; }
            if (!dfsVisited[e->to]) dfsVisit(e->to, dst, cost + e->cost);   // recursion
        }
    }
    dfsPath.pop();                      // BACKTRACK: undo the step
    dfsVisited[u] = false;              // the device can be used by another path
    // step-by-step mode only: print the POP step and the stack after backtracking
    if (dfsVerbose) {
        dfsStep++;
        stepHeader(dfsStep, "POP", COL_YELLOW, devById[u]->name, "backtrack: device unmarked");
        stepField("Stack", dfsPath.isEmpty() ? string("(empty - search finished)") : dfsPath.toString(" -> "));
        cout << "\n";
    }
}
// Function to find all simple paths from src to dst (also counts the paths through each device)
int analyzePaths(int src, int dst, bool verbose) {
    // reset the visited flags and the 'paths passing through' counters
    for (int i = 0; i < MAX_DEVICES; i++) { dfsVisited[i] = false; dfsPass[i] = 0; }
    // start with a fresh, empty stack
    dfsPath = Stack();
    // reset all counters from any earlier run
    dfsTotal = 0;
    dfsStep = 0;
    dfsStored = 0;
    dfsCapped = false;
    // remember if the steps should be printed
    dfsVerbose = verbose;
    // start the DFS from the entry point with cost 0
    dfsVisit(src, dst, 0);
    // return the number of paths found
    return dfsTotal;
}
// Function to show all attack paths found by DFS
void allPathsUI(bool skipAsk = false) {
    printSub("All attack paths (recursive DFS)");
    // no links means no attack path is possible, so show an error
    if (countLinks() == 0) { msgErr("The network has no connections. Add connections in Module 2 first."); return; }
    // make sure the entry point and target are chosen (stop if the user cancels)
    if (!ensureEndpoints(skipAsk)) return;
    // ask the user if every DFS step should be shown
    bool verbose = readYesNo("  Show every DFS step (push / pop)? (y/n) : ");
    cout << "\n";
    // print the yellow 'analyzing' label
    printTag("ANALYZING ATTACK PATHS", COL_YELLOW);
    cout << "\n\n";
    // run the DFS and keep the number of paths found
    int total = analyzePaths(attackSrc, attackDst, verbose);
    // heading with the names of the entry point and the target
    printSub("Attack paths: " + devById[attackSrc]->name + " to " + devById[attackDst]->name);
    // no path found = the target cannot be reached (good for security, so it is shown in green)
    if (total == 0) {
        msgOk("No attack path exists. The target cannot be reached from this entry point.");
        return;
    }
    // find the cheapest saved path: assume the first one is the best...
    int best = 0;
    // ...and replace it whenever a cheaper path is found (lowest cost = easiest for the attacker)
    for (int i = 1; i < dfsStored; i++)
        if (dfsStoreCost[i] < dfsStoreCost[best]) best = i;
    // column widths of the table
    const int w[4] = {4, 46, 5, 9};
    // print the table heading
    tableHeader(Row().add("No.").add("Attack path (route)").add("Cost").add("Remark"), w);
    // one table row for every saved path
    for (int i = 0; i < dfsStored; i++) {
        // route will hold the path as text
        string route;
        // go through the devices of this path from start to end
        for (int k = 0; k < dfsStoreLen[i]; k++) {
            // put -> between the device names
            if (k > 0) route += "->";
            // add the device name
            route += devById[dfsStoreNodes[i][k]]->name;
        }
        // the easiest path is green, the others are yellow
        int col = (i == best) ? COL_GREEN : COL_YELLOW;
        // print the row: number, route, cost and the word EASIEST for the best path
        tableRow(Row().add(itos(i + 1)).add(route).add(itos(dfsStoreCost[i]), col).add(i == best ? "EASIEST" : "", COL_GREEN), w);
    }
    // print the bottom line of the table
    tableLine(w, 4);
    cout << "\n";
    // show the total number of paths found
    msgWarn("Total attack paths found: " + itos(total));
    // tell the user if the search stopped at the safety limit
    if (dfsCapped) msgWarn("The search stopped at " + itos(PATH_CAP) + " paths (safety limit).");
    // tell the user if only the first MAX_STORE paths are listed
    if (total > dfsStored) msgInfo("Only the first " + itos(MAX_STORE) + " paths are listed.");
}
// ---- PART 2 : EASIEST ATTACK PATH (Dijkstra + min-heap) ----
//  Valid because every link difficulty is non-negative (1..10).
// Function to find the lowest-cost attack path using Dijkstra's algorithm
// Dijkstra's algorithm finds the path with the LOWEST total cost.
//  dist[v]   = lowest cost found so far from the entry point to device v
//  parent[v] = the device that comes just before v on that cheapest path
//  done[v]   = true when the cheapest distance of v is final
// The min-heap always gives the closest unfinished device first.
void easiestPathUI(bool skipAsk = false) {
    printSub("Easiest attack path (Dijkstra's algorithm)");
    // no links means no attack path is possible, so show an error
    if (countLinks() == 0) { msgErr("The network has no connections. Add connections in Module 2 first."); return; }
    // make sure the entry point and target are chosen (stop if the user cancels)
    if (!ensureEndpoints(skipAsk)) return;
    // ask the user if every Dijkstra step should be shown
    bool verbose = readYesNo("  Show every Dijkstra step? (y/n) : ");
    // copy the global entry point and target into short local names
    int src = attackSrc, dst = attackDst;
    // dist = cheapest distance of each device, parent = previous device on that path
    int dist[MAX_DEVICES], parent[MAX_DEVICES];
    // done[v] = true when device v is finished (its distance cannot get better)
    bool done[MAX_DEVICES];
    int order[MAX_DEVICES];            // devices in the order they were finalized (visited)
    // how many devices are in the 'order' list
    int orderCount = 0;
    // at the start every distance is INF (unknown), there is no parent and nothing is done
    for (int i = 0; i < MAX_DEVICES; i++) { dist[i] = INF; parent[i] = -1; done[i] = false; }
    // the min-heap that gives the closest device first
    MinHeap heap;
    // the distance from the entry point to itself is 0
    dist[src] = 0;
    // put the entry point in the heap
    heap.insert(0, src);
    cout << "\n";
    // print the yellow 'analyzing' label
    printTag("ANALYZING ATTACK PATHS", COL_YELLOW);
    cout << "\n\n";
    // step counter used only for printing
    int step = 0;
    // step-by-step mode only: print the starting state
    if (verbose) {
        stepHeader(0, "START", COL_CYAN, devById[src]->name, "entry point, distance 0");
        stepField("Heap", heap.toString());
        cout << "\n";
    }
    // repeat until the heap is empty (no device is left to check)
    while (!heap.isEmpty()) {
        // take the device with the smallest distance out of the heap
        HeapNode cur = heap.extractMin();            // closest unvisited device
        // u = the device that was taken out
        int u = cur.node;
        // the same device can be in the heap more than once, so skip old entries that are already done
        if (done[u]) continue;                       // skip outdated heap entries
        // u is now finished: its shortest distance is final
        done[u] = true;
        // remember the order in which devices were finished
        order[orderCount++] = u;
        // step-by-step mode only: print the POP step and the visited devices
        if (verbose) {
            step++;
            stepHeader(step, "POP", COL_YELLOW, devById[u]->name, "shortest distance = " + itos(dist[u]));
            string vis;
            for (int k = 0; k < orderCount; k++) { if (k > 0) vis += ", "; vis += devById[order[k]]->name; }
            stepField("Visited", vis);
        }
        // becomes true if at least one neighbour gets a cheaper distance
        bool relaxedAny = false;
        // check every neighbour of u
        for (Edge* e = adj[u]; e != NULL; e = e->next) {
            // v = the neighbour
            int v = e->to;
            // nd = new distance to v when we go through u (distance of u + link cost)
            int nd = dist[u] + e->cost;
            // relaxation: if the new distance is smaller than the old one, a cheaper route was found
            if (nd < dist[v]) {                      // relaxation: a cheaper route was found
                // step-by-step mode only: print PUSH (first time) or UPDATE (better distance)
                if (verbose) {
                    if (dist[v] == INF) stepField("PUSH", padRight(devById[v]->name, 10) + " distance " + itos(nd), COL_GREEN);
                    else stepField("UPDATE", padRight(devById[v]->name, 10) + " distance " + itos(dist[v]) + " -> " + itos(nd), COL_GREEN);
                }
                // save the better distance
                dist[v] = nd;
                // remember that we reached v through u
                parent[v] = u;
                // put v in the heap with its new distance
                heap.insert(nd, v);
                // at least one neighbour was improved
                relaxedAny = true;
            }
        }
        // step-by-step mode only: print the result of this step and the heap
        if (verbose) {
            if (!relaxedAny) stepField("Relax", "no cheaper route found", COL_GREY);
            stepField("Heap", heap.toString());
            cout << "\n";
        }
    }
    // show the distance table: distance and previous device of every device
    printSub("Distance table");
    // column widths of the table
    const int w[3] = {14, 19, 16};
    // print the table heading
    tableHeader(Row().add("Device").add("Distance from entry").add("Previous device"), w);
    // go through all devices of the network
    for (Device* d = devHead; d != NULL; d = d->next) {
        // the device is reachable if its distance is not INF
        bool reach = (dist[d->id] != INF);
        // print the row: name, distance (or 'unreachable') and previous device (or - if none)
        tableRow(Row().add(d->name).add(reach ? itos(dist[d->id]) : "unreachable", reach ? COL_DEFAULT : COL_GREEN)
                 .add(parent[d->id] >= 0 ? devById[parent[d->id]]->name : "-"), w);
    }
    // print the bottom line of the table
    tableLine(w, 3);
    printSub("Final result");
    // if the target distance is still INF, there is no way to reach it
    if (dist[dst] == INF) {
        msgOk("No attack path exists. The target cannot be reached from this entry point.");
        return;
    }
    // The parent array gives the path BACKWARDS (target -> ... -> entry point).
    // Pushing it on a stack and then popping reverses it, so it prints from entry point to target.
    Stack s;                                          // rebuild the path using the parent array
    // start at the target and follow the parents until -1 (the entry point has no parent)
    for (int v = dst; v != -1; v = parent[v]) s.push(v);
    // print the heading of the result
    cout << "  EASIEST ATTACK PATH:\n\n  ";
    // the result is printed in green
    setColor(COL_GREEN);
    // prev = the device printed before (-1 means nothing printed yet)
    int prev = -1;
    // take the devices out of the stack one by one
    while (!s.isEmpty()) {
        // v = the next device of the path
        int v = s.pop();
        // print the link cost between the previous device and this one
        if (prev != -1) cout << " -(" << getEdgeCost(prev, v) << ")-> ";
        // print the device name
        cout << devById[v]->name;
        // this device becomes the previous device
        prev = v;
    }
    // go back to the normal text color
    setColor(COL_DEFAULT);
    cout << "\n\n";
    // total cost of the easiest path (shown in red)
    printField("Total cost", itos(dist[dst]), COL_RED);
    cout << "  (a lower cost means an easier route for the attacker)\n";
}
// ---- SAVED ATTACK SCENARIOS : CRUD (Create, Read, Update, Delete) ----
//  A scenario remembers a name, an entry point, a target and a note.
//  Stored in a singly linked list.
// One saved scenario = one node of a singly linked list.
// Every node stores its data and a pointer 'next' to the following node.
struct Scenario {
    // scenario ID (unique number)
    int sid;
    // scenario name
    string name;
    // optional note
    string note;
    // ID of the entry point device
    int src;
    // ID of the target device
    int dst;
    // pointer to the next scenario (NULL for the last one)
    Scenario* next;
};
// head of the list (the first scenario); NULL means the list is empty
Scenario* scenHead = NULL;
// how many scenarios are saved
int scenCount = 0;
// the ID that the next new scenario will get
int scenNextId = 1;
// search the list for a scenario by its ID; returns NULL if not found
Scenario* scenFind(int sid) {
    // start at the head and move from node to node
    for (Scenario* s = scenHead; s != NULL; s = s->next)
        // found it, so return it
        if (s->sid == sid) return s;
    // reached the end without finding it
    return NULL;
}
// search the list for a scenario by name (ignores capital letters); exceptSid is skipped (used when updating)
Scenario* scenFindByName(const string& name, int exceptSid) {
    // convert the wanted name to lowercase so the comparison ignores capital letters
    string want = toLower(name);
    // go through the list and return the first scenario with the same name (a different scenario)
    for (Scenario* s = scenHead; s != NULL; s = s->next)
        if (s->sid != exceptSid && toLower(s->name) == want) return s;
    // no scenario with that name
    return NULL;
}
// Function to create a new scenario (CREATE)
Scenario* scenarioAdd(const string& name, const string& note, int src, int dst) {
    // create a new node in memory
    Scenario* n = new Scenario;
    // give it the next free ID, then increase the counter
    n->sid = scenNextId++;
    // store the name
    n->name = name;
    // store the note
    n->note = note;
    // store the entry point
    n->src = src;
    // store the target
    n->dst = dst;
    // it will be the last node, so it points to nothing
    n->next = NULL;
    // if the list is empty, the new node becomes the head
    if (scenHead == NULL) {
        scenHead = n;
    } else {
        // otherwise walk to the last node of the list...
        Scenario* t = scenHead;
        // ...(the last node is the one whose next is NULL)
        while (t->next != NULL) t = t->next;
        // ...and link the new node after it
        t->next = n;
    }
    // one more scenario in the list
    scenCount++;
    // return the new scenario
    return n;
}
// Function to delete a scenario (DELETE)
bool scenarioDelete(int sid) {
    // prev = the node before s (NULL while s is the head)
    Scenario* prev = NULL;
    // search the list; prev follows one step behind s
    for (Scenario* s = scenHead; s != NULL; prev = s, s = s->next) {
        // found the scenario to delete
        if (s->sid == sid) {
            // deleting the head: the head moves to the next node
            if (prev == NULL) scenHead = s->next;
            // deleting a middle or last node: the previous node skips over s
            else prev->next = s->next;
            // free the memory of the deleted node
            delete s;
            // one scenario less in the list
            scenCount--;
            // deleted successfully
            return true;
        }
    }
    // no scenario with that ID was found
    return false;
}
// delete all scenarios one by one (used when a new network is loaded) and restart the IDs from 1
void scenarioClear() {
    while (scenHead != NULL) scenarioDelete(scenHead->sid);
    scenNextId = 1;
}
// a scenario can be used only if both of its devices still exist (not deleted)
bool scenarioValid(const Scenario* s) {
    return devById[s->src] != NULL && devById[s->dst] != NULL;
}
// return the device name, or (deleted) if the device no longer exists
string deviceNameOrMissing(int id) {
    return devById[id] != NULL ? devById[id]->name : string("(deleted)");
}
// Function to list all scenarios in a table (READ)
// column widths of the scenario table: ID, Scenario, Entry, Target, Note
const int SCEN_W[5] = {3, 16, 10, 10, 20};
void listScenarios() {
    // nothing saved yet, so just show a message
    if (scenCount == 0) {
        msgInfo("No saved scenarios yet. Choose Create to add one.");
        return;
    }
    // print the table heading
    tableHeader(Row().add("ID").add("Scenario").add("Entry").add("Target").add("Note"), SCEN_W);
    // go through the linked list from the head to the end
    for (Scenario* s = scenHead; s != NULL; s = s->next) {
        // print one row; a deleted device is shown in red
        tableRow(Row().add(itos(s->sid)).add(s->name)
                 .add(deviceNameOrMissing(s->src), devById[s->src] != NULL ? COL_DEFAULT : COL_RED)
                 .add(deviceNameOrMissing(s->dst), devById[s->dst] != NULL ? COL_DEFAULT : COL_RED)
                 .add(s->note), SCEN_W);
    }
    // print the bottom line of the table
    tableLine(SCEN_W, 5);
}
// ask for a scenario id; returns NULL if cancelled
Scenario* chooseScenario(const string& prompt) {
    // keep asking until the user gives a valid ID or presses Enter to cancel
    while (true) {
        // ask for the scenario ID
        string line = readLine("  " + padRight(prompt, 22) + ": ");
        // empty input means the user cancelled
        if (line.empty()) return NULL;
        int v = 0;
        Scenario* s = NULL;
        // convert the text to a number and search for the scenario with that ID
        if (parseInt(line, v)) s = scenFind(v);
        // not found: show an error and ask again
        if (s == NULL) { msgErr("No scenario with that ID. (Press Enter to cancel)"); continue; }
        // found: return it
        return s;
    }
}
void createScenarioUI() {
    printSub("Create attack scenario");
    // a scenario needs an entry point and a target, so at least 2 devices are required
    if (devCount < 2) { msgErr("You need at least 2 devices to create a scenario."); return; }
    // name of the new scenario
    string name;
    // keep asking until a valid name is entered
    while (true) {
        // ask for the name
        name = readLine("  Enter Scenario Name : ");
        // the name cannot be empty
        if (name.empty()) { msgErr("Name cannot be empty."); continue; }
        // the name must be unique (-1 means no scenario is skipped in the check)
        if (scenFindByName(name, -1) != NULL) { msgErr("A scenario with this name already exists."); continue; }
        // the name is valid, so leave the loop
        break;
    }
    cout << "\n";
    // show the device list so the user can see the IDs
    showDevicesTable();
    cout << "\n";
    // choose the entry point
    int s = chooseDevice("Entry point device ID", -1);
    // the user cancelled
    if (s < 0) { msgInfo("Cancelled."); return; }
    // choose the target (it cannot be the same as the entry point)
    int t = chooseDevice("Target device ID", s);
    // the user cancelled
    if (t < 0) { msgInfo("Cancelled."); return; }
    // optional note (can be empty)
    string note = readLine("  Note (optional)     : ");
    // CREATE: add the scenario at the end of the linked list
    Scenario* n = scenarioAdd(name, note, s, t);
    cout << "\n";
    // success message with the new scenario number
    msgOk("Scenario #" + itos(n->sid) + " created: " + name + " (" + devById[s]->name + " -> " + devById[t]->name + ").");
}
void readScenariosUI() {
    printSub("Saved attack scenarios");
    // READ: show all saved scenarios in a table
    listScenarios();
    // show how many scenarios are saved
    if (scenCount > 0) cout << "\n  Total scenarios: " << scenCount << "\n";
}
void updateScenarioUI() {
    printSub("Update attack scenario");
    // nothing to update if there are no scenarios
    if (scenCount == 0) { msgInfo("No saved scenarios yet."); return; }
    // show the list so the user can see the IDs
    listScenarios();
    cout << "\n";
    // ask which scenario to update
    Scenario* sc = chooseScenario("Scenario ID to update");
    // the user cancelled
    if (sc == NULL) return;
    // the user can press Enter to keep a value as it is
    msgInfo("Press Enter to keep the current value.");
    cout << "\n";
    // keep asking until the name is valid
    while (true) {
        // ask for the new name
        string name = readLine("  New Name [" + sc->name + "] : ");
        // Enter pressed: keep the old name
        if (name.empty()) break;
        // the new name must not be used by another scenario
        if (scenFindByName(name, sc->sid) != NULL) { msgErr("A scenario with this name already exists."); continue; }
        // UPDATE: save the new name
        sc->name = name;
        break;
    }
    // ask if the entry point and target should be changed too
    if (readYesNo("  Change the entry point and target? (y/n) : ")) {
        // at least 2 devices are needed
        if (devCount < 2) {
            msgErr("You need at least 2 devices.");
        } else {
            cout << "\n";
            showDevicesTable();
            cout << "\n";
            // choose the new entry point
            int s = chooseDevice("New entry point ID", -1);
            if (s >= 0) {
                // choose the new target
                int t = chooseDevice("New target ID", s);
                // UPDATE: save the new entry point and target
                if (t >= 0) { sc->src = s; sc->dst = t; }
            }
        }
    }
    // ask for the new note (Enter = keep the old one, - = clear the note)
    string note = readLine("  New Note (Enter = keep, - = clear) : ");
    // a single - clears the note
    if (note == "-") sc->note = "";
    // a new text replaces the old note
    else if (!note.empty()) sc->note = note;
    cout << "\n";
    msgOk("Scenario #" + itos(sc->sid) + " updated successfully!");
}
void deleteScenarioUI() {
    printSub("Delete attack scenario");
    // nothing to delete if there are no scenarios
    if (scenCount == 0) { msgInfo("No saved scenarios yet."); return; }
    // show the list so the user can see the IDs
    listScenarios();
    cout << "\n";
    // ask which scenario to delete
    Scenario* sc = chooseScenario("Scenario ID to delete");
    // the user cancelled
    if (sc == NULL) return;
    // ask for confirmation before deleting
    if (!readYesNo("  Delete scenario \"" + sc->name + "\"? (y/n) : ")) { msgInfo("Cancelled."); return; }
    // save the name first, because the node will be deleted
    string name = sc->name;
    // DELETE: remove the scenario from the linked list
    scenarioDelete(sc->sid);
    msgOk("Scenario \"" + name + "\" deleted successfully!");
}
void runScenarioUI() {
    printSub("Run a saved scenario");
    // nothing to run if there are no scenarios
    if (scenCount == 0) { msgInfo("No saved scenarios yet. Choose Create to add one."); return; }
    // show the list so the user can see the IDs
    listScenarios();
    cout << "\n";
    // ask which scenario to run
    Scenario* sc = chooseScenario("Scenario ID to run");
    // the user cancelled
    if (sc == NULL) return;
    // a scenario cannot run if one of its devices was deleted
    if (!scenarioValid(sc)) {
        msgErr("This scenario uses a device that was deleted. Update the scenario first.");
        return;
    }
    // load the entry point and target of the scenario into the global variables
    attackSrc = sc->src;
    attackDst = sc->dst;
    cout << "\n";
    msgOk("Running scenario: " + sc->name + " (" + devById[attackSrc]->name + " -> " + devById[attackDst]->name + ")");
    // run the DFS part (true = do not ask again for the entry point and target)
    allPathsUI(true);
    cout << "\n";
    // run the Dijkstra part with the same entry point and target
    easiestPathUI(true);
}
// ---- MODULE 3 MENU ----
void module3Menu() {
    // show the menu again and again until the user chooses 0
    while (true) {
        // clear the screen and print the title
        clearScreen();
        printTitle("MODULE 3 : ATTACK PATH ANALYSIS", COL_CYAN);
        // if an entry point and target are chosen, show them at the top of the menu
        if (endpointsValid()) {
            cout << "\n";
            printField("Entry point", devById[attackSrc]->name, COL_YELLOW);
            printField("Target", devById[attackDst]->name, COL_YELLOW);
        }
        cout << "\n";
        // print the menu (options 1-3 = analysis, options 4-8 = scenarios CRUD, 0 = back)
        setColor(COL_MAGENTA); cout << "  ATTACK PATH ANALYSIS\n"; setColor(COL_DEFAULT);
        menuItem("1", "Choose entry point and target");
        menuItem("2", "Find ALL attack paths (recursive DFS)");
        menuItem("3", "Find the EASIEST attack path (Dijkstra)");
        cout << "\n";
        setColor(COL_MAGENTA); cout << "  SAVED ATTACK SCENARIOS (CRUD)\n"; setColor(COL_DEFAULT);
        menuItem("4", "Create a scenario");
        menuItem("5", "Read (list) scenarios");
        menuItem("6", "Update a scenario");
        menuItem("7", "Delete a scenario");
        menuItem("8", "Run a saved scenario");
        cout << "\n";
        menuItem("0", "BACK TO MAIN MENU");
        cout << "\n";
        // read the user's choice (only 0 to 8 is accepted)
        int c = readInt("  Select an option : ", 0, 8);
        // 0 = go back to the main menu
        if (c == 0) return;
        // clear the screen again and print the title before the chosen option runs
        clearScreen();
        printTitle("MODULE 3 : ATTACK PATH ANALYSIS", COL_CYAN);
        // call the function that matches the chosen option
        switch (c) {
            case 1:
                printSub("Choose entry point and target");
                if (chooseEndpoints()) {
                    cout << "\n";
                    msgOk("Entry point: " + devById[attackSrc]->name + "   Target: " + devById[attackDst]->name);
                }
                break;
            case 2: allPathsUI(); break;
            case 3: easiestPathUI(); break;
            case 4: createScenarioUI(); break;
            case 5: readScenariosUI(); break;
            case 6: updateScenarioUI(); break;
            case 7: deleteScenarioUI(); break;
            case 8: runScenarioUI(); break;
        }
        // wait for the user to press Enter, then show the menu again
        pauseScreen();
    }
}
// ==================================================
// MODULE 4: RISK RANKING AND PATCH ADVICE
// DEVELOPED BY: HAFIZA HINA
// ==================================================
// Data structures : max-heap, array (vector)
// Algorithms      : heap sort, heap insertion, extract maximum
// This module is built on the heap code written by Hafiza Hina
// (MaxHeap class, heapify, heap sort, tree and array display).
// It now reads the REAL devices of Module 1 and the REAL attack paths of Module 3.
// Device information stored in the heap
// the data of one device inside the heap
struct RiskDevice {
    // device ID (the same ID that Module 1 uses)
    int id;          // device id shared with Module 1
    // name of the device
    string name;
    // risk score from 1 to 10
    int risk;        // risk score 1..10
    // number of attack paths that pass through this device (it comes from Module 3)
    int blocked;     // number of attack paths that pass through this device
};
// Max Heap
// max-heap stored in a vector: the device with the BIGGEST risk is always at heap[0]
class MaxHeap {
// public means that the code outside of the class can use these members
public:
    // the vector that holds the heap entries
    vector<RiskDevice> heap;
    // heapify: moves the entry at position i down until the max-heap rule is correct
    // Heapify: maintain max heap
    // i is the position that is checked
    void heapify(int i) {
        // size = number of entries in the heap
        int size = (int)heap.size();
        // largest = the position with the biggest risk; start by assuming it is i
        int largest = i;
        // position of the left child
        int left = 2 * i + 1;
        // position of the right child
        int right = 2 * i + 2;
        // if the left child exists and its risk is bigger, it becomes the largest
        if (left < size && heap[left].risk > heap[largest].risk)
            largest = left;
        // if the right child exists and its risk is bigger, it becomes the largest
        if (right < size && heap[right].risk > heap[largest].risk)
            largest = right;
        // if a child is bigger than the entry at i
        if (largest != i) {
            // swap the two entries
            swap(heap[i], heap[largest]);
            // repeat for the child's position, because the swapped entry may still be too small there
            heapify(largest);
        }
    }
    // insert: add a new device at the end, then move it up until the rule is correct
    // Insert device
    // add the new device at the end of the vector
    void insert(RiskDevice d) {
        // i = position of the new device
        heap.push_back(d);
        // keep moving up while the parent has a smaller risk
        int i = (int)heap.size() - 1;
        while (i > 0 &&
               heap[(i - 1) / 2].risk < heap[i].risk) {
            // swap the device with its parent
            swap(heap[i], heap[(i - 1) / 2]);
            // move up to the parent's position
            i = (i - 1) / 2;
        }
    }
    // Extract maximum risk device
    // removes and returns the device with the biggest risk
    RiskDevice extractMax() {
        // the biggest risk is at the top (index 0), so save it to return later
        RiskDevice maxDevice = heap[0];
        // move the last entry to the top
        heap[0] = heap.back();
        // remove the last place of the vector
        heap.pop_back();
        // if the heap is not empty
        if (!heap.empty())
            // move the new top entry down to fix the heap
            heapify(0);
        // return the saved device
        return maxDevice;
    }
    // prints the heap as an array in a table
    // Display heap as array (in a table)
    // width of the columns: Index, Device, Risk, Parent
    void showArray() {
        // print the table heading
        const int w[4] = {6, 16, 6, 8};
        // go through all entries
        tableHeader(Row().add("Index").add("Device").add("Risk").add("Parent"), w);
        // the parent of position i is (i - 1) / 2; the root (position 0) has no parent
        for (int i = 0; i < (int)heap.size(); i++) {
            // print the row: index, name, risk (coloured) and parent
            string parent = (i == 0) ? "root" : itos((i - 1) / 2);
            tableRow(Row().add(itos(i)).add(heap[i].name)
                     .add(itos(heap[i].risk), riskColor(heap[i].risk)).add(parent), w);
        // print the bottom border
        }
        tableLine(w, 4);
    }
    // Display heap as tree (sideways: the root is on the left)
    // prints the heap as a tree turned to the side: the root is on the left
    void showTree(int i, int space) {
        // if the position does not exist, there is nothing to print
        if (i >= (int)heap.size())
            // add more space for every level of the tree
            return;
        // print the right child first, so it appears above its parent
        space += 8;
        // two spaces at the start of the line
        showTree(2 * i + 2, space);       // right child is printed above
        // print the spaces for the level of this entry
        cout << "  ";
        for (int j = 8; j < space; j++)
            cout << " ";
        // use the colour of the risk
        setColor(riskColor(heap[i].risk));
        // print the name and the risk of the device
        cout << heap[i].name << "(" << heap[i].risk << ")" << endl;
        // back to normal colour
        setColor(COL_DEFAULT);
        // print the left child last, so it appears below its parent
        showTree(2 * i + 1, space);       // left child is printed below
    }
    // prints a short explanation and then the tree
    void displayTree() {
        // explain how to read the tree
        cout << "  Sideways tree: the root is on the left, the right child is above its parent.\n\n";
        // start with the root (position 0)
        showTree(0, 0);
    }
    // Get a copy of heap
    // returns a copy of the heap vector
    vector<RiskDevice> getDevices() {
        // give back the copy
        return heap;
    }
};
// Heap sort
// heapify for the heap sort: only the first n entries are part of the heap
void heapifySort(vector<RiskDevice>& a, int n, int i) {
    // largest = the position with the biggest risk; start by assuming it is i
    int largest = i;
    // position of the left child
    int l = 2 * i + 1;
    // position of the right child
    int r = 2 * i + 2;
    // if the left child is inside the heap and its risk is bigger, it becomes the largest
    if (l < n && a[l].risk > a[largest].risk)
        largest = l;
    // if the right child is inside the heap and its risk is bigger, it becomes the largest
    if (r < n && a[r].risk > a[largest].risk)
        largest = r;
    // if a child is bigger than the entry at i
    if (largest != i) {
        // swap the two entries
        swap(a[i], a[largest]);
        // repeat for the child's position
        heapifySort(a, n, largest);
    }
}
// Function to sort the devices with Heap Sort (the result is in ascending order of risk)
// heap sort: first build a max-heap, then move the biggest entry to the end again and again
void heapSort(vector<RiskDevice>& a) {
    // n = number of devices
    int n = (int)a.size();
    // build the max-heap: start from the last parent and go up to the root
    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifySort(a, n, i);
    // sort: swap the top (biggest) with the last entry of the heap, then shrink the heap and fix the top
    // Sort
    for (int i = n - 1; i > 0; i--) {
        // the biggest entry goes to the end of the heap area
        swap(a[0], a[i]);
        // fix the top of the smaller heap
        heapifySort(a, i, 0);
    }
}
// ---- Connection with the other modules ----
// number of attack paths that were found (-1 means the paths are not known)
int riskTotalPaths = -1;   // number of attack paths used for the counts (-1 = not available)
// Function to build the max-heap from the real devices of Module 1.
// If an entry point and a target are selected (Module 3), the number of attack paths through
// every device is calculated with the DFS of Module 3.
// puts the real devices of Module 1 into the max-heap and adds the attack path counts of Module 3
void buildRiskHeap(MaxHeap& h) {
    // start with "not known"
    riskTotalPaths = -1;
    // haveCounts is true when the attack path counts are available
    bool haveCounts = false;
    // the counts need a chosen entry point and target, and at least one link
    if (endpointsValid() && countLinks() > 0) {
        // run the DFS of Module 3 and keep the total number of paths
        riskTotalPaths = analyzePaths(attackSrc, attackDst, false);
        // the counts are available now
        haveCounts = true;
    }
    // go through all devices of Module 1
    for (Device* d = devHead; d != NULL; d = d->next) {
        // r is the heap entry of this device
        RiskDevice r;
        // copy the ID
        r.id = d->id;
        // copy the name
        r.name = d->name;
        // copy the risk
        r.risk = d->risk;
        // number of attack paths through the device (0 if the counts are not available)
        r.blocked = haveCounts ? dfsPass[d->id] : 0;
        // insert the entry in the max-heap
        h.insert(r);
    }
}
// returns the attack path count as text, for example "3 of 5"
string pathsText(const RiskDevice& r) {
    // "-" means that the number is not known
    if (riskTotalPaths < 0) return "-";
    // number of paths through the device + " of " + total number of paths
    return itos(r.blocked) + " of " + itos(riskTotalPaths);
}
// ---- RISK RANKING ----
// Function to show the devices ranked from the highest risk to the lowest risk
// prints the devices from the highest risk to the lowest risk (the vector is in ascending order)
void showRanking(const vector<RiskDevice>& ascending) {
    // width of the columns: Rank, Device, IP Address, Risk, Attack paths
    const int w[5] = {5, 16, 16, 6, 12};
    // print the table heading
    tableHeader(Row().add("Rank").add("Device").add("IP Address").add("Risk").add("Attack paths"), w);
    // rank = position in the ranking
    int rank = 1;
    // go from the end of the vector (highest risk) to the start
    for (int i = (int)ascending.size() - 1; i >= 0; i--, rank++) {
        // r is the entry at this position
        const RiskDevice& r = ascending[i];
        // print the row: rank, name, IP, risk (coloured) and attack paths
        tableRow(Row().add("#" + itos(rank)).add(r.name).add(devById[r.id]->ip)
                 .add(itos(r.risk), riskColor(r.risk)).add(pathsText(r)), w);
    }
    // print the bottom border
    tableLine(w, 5);
}
// Function to rank the devices by risk (max-heap and heap sort)
// builds the heap, sorts the devices and prints the ranking
void riskRankingUI() {
    // print the heading
    printSub("Risk ranking (max-heap + heap sort)");
    // no devices, so nothing to rank
    if (devCount == 0) { msgErr("No devices available! Add devices in Module 1 first."); return; }
    // h is the max-heap
    MaxHeap h;
    // fill the heap with the real devices
    buildRiskHeap(h);
    // explain step 1
    cout << "  Step 1: every device is inserted into a MAX-HEAP (highest risk on top)\n\n";
    // show the heap as an array
    h.showArray();
    // take a copy of the heap data
    vector<RiskDevice> sorted = h.getDevices();
    // sort the copy with heap sort
    heapSort(sorted);
    // explain step 2
    cout << "\n  Step 2: HEAP SORT arranges the devices (the final ranking is shown below)\n";
    // print the heading of the ranking
    printSub("Devices ranked by risk");
    // show the ranking
    showRanking(sorted);
    // go to the next line
    cout << "\n";
    // if the attack paths are not known
    if (riskTotalPaths < 0)
        // tell the user how to get them
        msgInfo("Select an entry point and a target in Module 3 to see the attack paths of each device.");
    else
        // otherwise explain what the "Attack paths" column means
        msgInfo("Attack paths = how many of the " + itos(riskTotalPaths) + " attack paths pass through the device.");
    // print a green label
    printTag("RISK ASSESSMENT COMPLETE", COL_GREEN);
    // go to the next line
    cout << "\n";
}
// ---- PATCH ADVICE ----
//  Count how many simple attack paths contain each intermediate device.
//  The entry point and the target are not patch candidates.
//  Ties are broken by the higher risk score.
// Function to decide if device x is a better patch choice than device y
// returns true if device x is a better choice to patch than device y
bool betterPatch(const RiskDevice& x, const RiskDevice& y) {
    // the device on more attack paths is better
    if (x.blocked != y.blocked) return x.blocked > y.blocked;
    // if the number of paths is equal, the device with the higher risk is better
    return x.risk > y.risk;
}
// Function to recommend the device that should be patched first
// finds the best device to patch and prints the table with the advice
void recommendPatch(vector<RiskDevice> a, int totalPaths) {
    // an empty list, nothing to recommend
    if (a.empty()) {
        // show an error message
        msgErr("No devices available!");
        // stop
        return;
    }
    // keep only the intermediate devices that are on at least one attack path
    // candidates will hold the devices that are possible to patch
    vector<RiskDevice> candidates;
    // go through all devices
    for (int i = 0; i < (int)a.size(); i++) {
        // the entry point and the target are skipped
        if (a[i].id == attackSrc || a[i].id == attackDst) continue;
        // keep the device only if at least one attack path passes through it
        if (a[i].blocked > 0) candidates.push_back(a[i]);
    }
    // if no device is left, there is nothing to patch
    if (candidates.empty()) {
        // tell the user
        msgInfo("No intermediate device is on an attack path (the target is reached directly). Nothing to recommend.");
        // stop
        return;
    }
    // find the best device: most attack paths, then the higher risk score
    // best = position of the best candidate so far
    int best = 0;
    // compare every other candidate with the best one
    for (int i = 1; i < (int)candidates.size(); i++) {
        // if this candidate is better, it becomes the best
        if (betterPatch(candidates[i], candidates[best]))
            best = i;
    }
    // chosen = the device that is recommended
    RiskDevice chosen = candidates[best];
    // sort the candidates for the table (selection sort with the same rule)
    // sort the candidates with selection sort (best first) so the table is ordered
    for (int i = 0; i < (int)candidates.size() - 1; i++) {
        // pick = position of the best entry in the unsorted part
        int pick = i;
        // look at the rest of the unsorted part
        for (int j = i + 1; j < (int)candidates.size(); j++)
            // if a better entry is found, remember its position
            if (betterPatch(candidates[j], candidates[pick])) pick = j;
        // put the best entry at position i
        swap(candidates[i], candidates[pick]);
    }
    // width of the columns: Priority, Device, Attack paths, Blocked, Risk
    const int w[5] = {8, 14, 13, 9, 5};
    // print the table heading
    tableHeader(Row().add("Priority").add("Device").add("Attack paths").add("Blocked").add("Risk"), w);
    // go through the sorted candidates
    for (int i = 0; i < (int)candidates.size(); i++) {
        // r is the candidate of this row
        const RiskDevice& r = candidates[i];
        // the first (best) row is green
        int col = (i == 0) ? COL_GREEN : COL_DEFAULT;
        // print the row: priority, name, attack paths, percentage of the paths that are blocked and risk
        tableRow(Row().add("#" + itos(i + 1), col).add(r.name, col).add(itos(r.blocked) + " of " + itos(totalPaths), col)
                 .add(itos(r.blocked * 100 / totalPaths) + "%", col).add(itos(r.risk), riskColor(r.risk)), w);
    }
    // print the bottom border
    tableLine(w, 5);
    // go to the next line
    cout << "\n";
    // print a green label
    printTag("PATCH RECOMMENDATION GENERATED", COL_GREEN);
    // go to the next line
    cout << "\n\n";
    // green colour for the heading
    setColor(COL_GREEN);
    // print the heading of the recommendation
    cout << "  Recommended Device to Patch First:\n\n";
    // back to normal colour
    setColor(COL_DEFAULT);
    // show the name of the device
    printField("Device", chosen.name, COL_GREEN);
    // show how many attack paths are blocked if the device is patched
    printField("Blocked attack paths", itos(chosen.blocked) + " of " + itos(totalPaths), COL_GREEN);
    // show the risk score
    printField("Risk score", itos(chosen.risk), riskColor(chosen.risk));
    // go to the next line
    cout << "\n";
    // if the device is on every attack path
    if (chosen.blocked == totalPaths)
        // tell the user that patching it stops all of them
        msgInfo(chosen.name + " is on every attack path, so fixing it stops all of them.");
}
// Function to prepare and show the patch recommendation
// checks the data, finds the attack paths and shows the patch advice
void patchAdviceUI() {
    // print the heading
    printSub("Patch recommendation");
    // no devices, so nothing to do
    if (devCount == 0) { msgErr("No devices available! Add devices in Module 1 first."); return; }
    // without connections there are no attack paths
    if (countLinks() == 0) { msgErr("The network has no connections. Add connections in Module 2 first."); return; }
    // make sure that an entry point and a target are chosen (the user is asked if they are not)
    if (!ensureEndpoints()) return;
    // h is the max-heap
    MaxHeap h;
    // fill the heap and count the attack paths
    buildRiskHeap(h);
    // go to the next line
    cout << "\n";
    // print a yellow label
    printTag("ANALYZING ATTACK PATHS", COL_YELLOW);
    // go to the next line
    cout << "\n\n";
    // if there is no attack path, there is nothing to patch
    if (riskTotalPaths == 0) {
        // show a success message
        msgOk("No attack path exists from " + devById[attackSrc]->name + " to " + devById[attackDst]->name + ". Nothing to patch.");
        // stop
        return;
    }
    // show the entry point
    printField("Entry point", devById[attackSrc]->name, COL_YELLOW);
    // show the target
    printField("Target", devById[attackDst]->name, COL_YELLOW);
    // show the number of attack paths (and a note if the search stopped at the limit)
    printField("Attack paths found", itos(riskTotalPaths) + (dfsCapped ? " (limit reached)" : ""), COL_YELLOW);
    // go to the next line
    cout << "\n";
    // find and print the best device to patch
    recommendPatch(h.getDevices(), riskTotalPaths);
}
// Function to display the heap as a tree
// shows the heap as a tree
void heapTreeUI() {
    // print the heading
    printSub("Max-heap as a tree");
    // no devices, so the heap is empty
    if (devCount == 0) { msgErr("Heap is empty! Add devices in Module 1 first."); return; }
    // h is the max-heap
    MaxHeap h;
    // fill the heap with the real devices
    buildRiskHeap(h);
    // print the tree
    h.displayTree();
}
// Function to display the heap as an array
// shows the heap as an array
void heapArrayUI() {
    // print the heading
    printSub("Max-heap as an array");
    // no devices, so the heap is empty
    if (devCount == 0) { msgErr("Heap is empty! Add devices in Module 1 first."); return; }
    // h is the max-heap
    MaxHeap h;
    // fill the heap with the real devices
    buildRiskHeap(h);
    // print the array table
    h.showArray();
}
// Function to extract the device with the maximum risk
// removes the biggest-risk device from the heap copy and shows the heap before and after
void extractMaxUI() {
    // print the heading
    printSub("Extract maximum risk device");
    // no devices, so the heap is empty
    if (devCount == 0) { msgErr("Heap is empty! Add devices in Module 1 first."); return; }
    // h is the max-heap
    MaxHeap h;
    // fill the heap with the real devices
    buildRiskHeap(h);
    // print the heading of the first table
    cout << "  Heap BEFORE extraction:\n\n";
    // show the heap before the extraction
    h.showArray();
    // remove the device with the biggest risk from the heap
    RiskDevice d = h.extractMax();
    // go to the next line
    cout << "\n";
    // green colour for the result
    setColor(COL_GREEN);
    // show the name and the risk of the removed device
    cout << "  Extracted: " << d.name << " | Risk: " << d.risk << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
    // explain what happened to the heap
    cout << "\n  Heap AFTER extraction (the last device moved to the root and was heapified):\n\n";
    // if the heap is empty now, tell the user
    if (h.heap.empty()) msgInfo("The heap is now empty.");
    // otherwise show the heap after the extraction
    else h.showArray();
    // go to the next line
    cout << "\n";
    // tell the user that the real devices are not changed
    msgInfo("Only the heap copy changed. The devices of the network were not removed.");
}
// ---- MODULE 4 MENU ----
// the menu of Module 4 (risk ranking and patch advice)
void module4Menu() {
    // repeat until the user chooses to go back
    while (true) {
        // clear the screen
        clearScreen();
        // print the title of the module
        printTitle("MODULE 4 : RISK RANKING AND PATCH RECOMMENDATIONS", COL_CYAN);
        // go to the next line
        cout << "\n";
        // option 1
        menuItem("1", "Add device (opens the registration of Module 1)");
        // option 2
        menuItem("2", "Rank devices by risk (max-heap + heap sort)");
        // option 3
        menuItem("3", "Recommend the device to patch first");
        // option 4
        menuItem("4", "Display heap as a tree");
        // option 5
        menuItem("5", "Display heap as an array");
        // option 6
        menuItem("6", "Extract the maximum risk device");
        // go to the next line
        cout << "\n";
        // option 0 goes back to the main menu
        menuItem("0", "BACK TO MAIN MENU");
        // go to the next line
        cout << "\n";
        // read the choice (0 to 6)
        int c = readInt("  Select an option : ", 0, 6);
        // 0 leaves this menu and goes back to the main menu
        if (c == 0) return;
        // clear the screen again
        clearScreen();
        // print the title again
        printTitle("MODULE 4 : RISK RANKING AND PATCH RECOMMENDATIONS", COL_CYAN);
        // call the function that belongs to the chosen option
        switch (c) {
            // add a device (Module 1)
            case 1: addDeviceUI(); break;
            // rank the devices by risk
            case 2: riskRankingUI(); break;
            // recommend the device to patch first
            case 3: patchAdviceUI(); break;
            // show the heap as a tree
            case 4: heapTreeUI(); break;
            // show the heap as an array
            case 5: heapArrayUI(); break;
            // extract the maximum risk device
            case 6: extractMaxUI(); break;
        }
        // wait for Enter, then show the menu again
        pauseScreen();
    }
}
// ==================================================
// MAIN PROGRAM: welcome screen, main menu, project information and demo data
// DEVELOPED BY: HAFIZA HINA
// ==================================================
// ---- RESET AND DEMO DATA ----
// Function to delete the whole scan history (and restart the scan numbers)
// deletes all scan records one by one from the head of the history list
void clearScanHistory() {
    // repeat until the list is empty
    while (histHead != NULL) {
        // h = the first record
        HistNode* h = histHead;
        // the second record becomes the head
        histHead = h->next;
        // free the memory of the first record
        delete h;
    }
    // the list is empty, so the tail is empty too
    histTail = NULL;
    // no records now
    histCount = 0;
    // the scan numbers start again from 1
    scanCounter = 0;
}
// Function to remove every device, connection, scenario and history entry
// removes everything: devices, links, history, scenarios and the scan queue
void resetNetwork() {
    // repeat until no device is left
    while (devHead != NULL) {
        // save the ID of the first device
        int id = devHead->id;
        // remove all links of this device
        graphRemoveLinksOf(id);
        // remove the device itself
        deleteDeviceRaw(id);
    }
    // clear the undo history
    undoDeque.clear();
    // clear the redo history
    redoDeque.clear();
    // delete all saved scenarios (Module 3)
    scenarioClear();
    // empty the scan queue
    while (qCount > 0) dequeueScan();
    // clear the scan history
    clearScanHistory();
    // forget the chosen entry point
    attackSrc = -1;
    // forget the chosen target
    attackDst = -1;
}
// Function to load the demo network (7 devices, 7 connections, 2 scenarios)
// creates a ready-made network, so the program does not start empty
void loadDemoNetwork() {
    // first remove all old data
    resetNetwork();
    // names of the 7 demo devices
    const char* names[7] = {"Internet", "Firewall", "WebSrv", "VPN", "AppSrv", "AdminPC", "Database"};
    // IP addresses of the 7 demo devices
    const char* ips[7]   = {"172.16.0.1", "10.0.0.1", "192.168.1.10", "10.0.0.5", "192.168.1.20", "172.16.5.15", "10.0.3.30"};
    // types of the 7 demo devices
    const char* types[7] = {"External", "Firewall", "Server", "Router", "Server", "Workstation", "Database"};
    // risk scores of the 7 demo devices
    int risks[7]         = {1, 3, 5, 6, 7, 8, 9};
    // add the devices one by one
    for (int i = 0; i < 7; i++) {
        // d holds the data of one device
        DevData d;
        // name
        d.name = names[i];
        // IP address
        d.ip = ips[i];
        // type
        d.type = types[i];
        // risk
        d.risk = risks[i];
        // add the device with ID i
        addDeviceRaw(i, d);
    }
    // from, to, difficulty
    // Internet can reach Firewall
    addEdgeRaw(0, 1, 2);   // Internet -> Firewall
    // Firewall can reach WebSrv
    addEdgeRaw(1, 2, 5);   // Firewall -> WebSrv
    // Firewall can reach VPN
    addEdgeRaw(1, 3, 7);   // Firewall -> VPN
    // WebSrv can reach AppSrv
    addEdgeRaw(2, 4, 4);   // WebSrv   -> AppSrv
    // VPN can reach AdminPC
    addEdgeRaw(3, 5, 6);   // VPN      -> AdminPC
    // AppSrv can reach Database
    addEdgeRaw(4, 6, 8);   // AppSrv   -> Database
    // AdminPC can reach Database
    addEdgeRaw(5, 6, 3);   // AdminPC  -> Database
    // save the first demo scenario (Module 3)
    scenarioAdd("Data-theft", "Attacker wants the customer database", 0, 6);
    // save the second demo scenario (Module 3)
    scenarioAdd("Admin-takeover", "Attacker wants the admin computer", 0, 5);
}
// Function to print a centered line
// prints a text in the middle of the line
void printCentered(const string& text, int color) {
    // pad = spaces needed on the left side to put the text in the centre
    int pad = (SCREEN_W - (int)text.size()) / 2;
    // if the text is too long, do not use a negative number
    if (pad < 0) pad = 0;
    // print the spaces
    printRepeat(' ', pad);
    // set the colour of the text
    setColor(color);
    // print the text and go to the next line
    cout << text << "\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// ---- FRAME: a bordered panel that is centered in the console window ----
// BOX_W = width of the whole frame
int BOX_W = 74;                  // total width of the frame (can change per screen)
// BOX_IN = width inside the frame (without the two side borders)
int BOX_IN = BOX_W - 2;          // width inside the frame
// changes the width of the frame
void setBoxWidth(int w) {
    // save the new width
    BOX_W = w;
    // calculate the width inside the frame
    BOX_IN = w - 2;
}
int boxMargin = 0;                 // spaces on the left, so the frame is centered
int boxColor = COL_CYAN;           // colour of the frame lines
// Function to calculate the left margin that centers the frame
// calculates how many spaces are needed on the left to put the frame in the middle of the console
void centerBox() {
    // free space = console width - frame width; half of it goes on the left
    boxMargin = (getConsoleWidth() - BOX_W) / 2;
    // a negative margin is not possible
    if (boxMargin < 0) boxMargin = 0;
}
// Function to print a horizontal border of the frame
// prints a border line of the frame, for example +=====+ or +-----+
void boxBorder(char ch) {
    // print the left margin
    printRepeat(' ', boxMargin);
    // colour of the frame
    setColor(boxColor);
    // left corner
    cout << "+";
    // print the border character as many times as the width inside the frame
    printRepeat(ch, BOX_IN);
    // right corner and new line
    cout << "+\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// start and end of one line inside the frame
// starts one line of the frame: margin and the left border
void boxBegin() {
    // print the left margin
    printRepeat(' ', boxMargin);
    // colour of the frame
    setColor(boxColor);
    // left border
    cout << "|";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// ends one line of the frame: the right border and a new line
void boxEnd() {
    // colour of the frame
    setColor(boxColor);
    // right border and new line
    cout << "|\n";
    // back to normal colour
    setColor(COL_DEFAULT);
}
// prints an empty line inside the frame
void boxBlank() {
    // left border
    boxBegin();
    // spaces for the whole width
    printRepeat(' ', BOX_IN);
    // right border
    boxEnd();
}
// Function to print a thin dotted separator inside the frame
// prints a line of dots inside the frame
void boxDots() {
    // left border
    boxBegin();
    // 5 spaces before the dots
    printRepeat(' ', 5);
    // grey colour for the dots
    setColor(COL_GREY);
    // print the dots (the width inside the frame minus 10)
    printRepeat('.', BOX_IN - 10);
    // back to normal colour
    setColor(COL_DEFAULT);
    // 5 spaces after the dots
    printRepeat(' ', 5);
    // right border
    boxEnd();
}
// Function to print a text in the center of the frame
// prints a text in the middle of the frame
void boxCenter(const string& text, int color) {
    // left = spaces on the left side of the text
    int left = (BOX_IN - (int)text.size()) / 2;
    // right = the spaces that are left on the right side
    int right = BOX_IN - left - (int)text.size();
    // left border
    boxBegin();
    // print the left spaces
    printRepeat(' ', left);
    // colour of the text
    setColor(color);
    // print the text
    cout << text;
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the right spaces
    printRepeat(' ', right);
    // right border
    boxEnd();
}
// Function to print a heading bar: the text sits on a bright bar that fills the frame
// prints a text on a coloured bar in the middle of the frame
void boxBar(const string& text, int color) {
    // left = spaces on the left side of the text
    int left = (BOX_IN - (int)text.size()) / 2;
    // right = the spaces that are left on the right side
    int right = BOX_IN - left - (int)text.size();
    // left border
    boxBegin();
    // coloured background for the bar
    setChip(color);
    // print the left spaces (they are coloured too)
    printRepeat(' ', left);
    // print the text
    cout << text;
    // print the right spaces
    printRepeat(' ', right);
    setColor(COL_DEFAULT);      // reset BEFORE the border so the bar stops at the frame
    // right border
    boxEnd();
}
// Function to print one row of big block letters: every '#' becomes a solid coloured block
// prints one row of big letters: every '#' becomes a coloured block and every other character stays empty
void boxBlocks(const string& row, int width, int color) {
    // make the row exactly 'width' characters long
    string r = padRight(row, width);
    // total = width of the row on the screen
    int total = width * 2;                 // every letter cell is 2 characters wide
    // left = spaces on the left side
    int left = (BOX_IN - total) / 2;
    // right = the spaces that are left on the right side
    int right = BOX_IN - left - total;
    // left border
    boxBegin();
    // print the left spaces
    printRepeat(' ', left);
    // go through the characters of the row
    for (size_t i = 0; i < r.size(); i++) {
        // a '#' gets a coloured background, every other character gets the normal one
        if (r[i] == '#') setChip(color); else setColor(COL_DEFAULT);
        // print 2 spaces (they show the colour as a block)
        cout << "  ";
    }
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the right spaces
    printRepeat(' ', right);
    // right border
    boxEnd();
}
// Function to print several colored pieces on one centered line
// prints several coloured texts on one line in the middle of the frame
void boxCenterRow(const Row& r, int gap) {
    // total = width of all gaps between the texts
    int total = gap * (r.n - 1);
    // add the length of every text
    for (int i = 0; i < r.n; i++) total += (int)r.cell[i].size();
    // left = spaces on the left side
    int left = (BOX_IN - total) / 2;
    // right = the spaces that are left on the right side
    int right = BOX_IN - left - total;
    // left border
    boxBegin();
    // print the left spaces
    printRepeat(' ', left);
    // go through all the texts of the row
    for (int i = 0; i < r.n; i++) {
        // colour of this text
        setColor(r.color[i]);
        // print the text
        cout << r.cell[i];
        // back to normal colour
        setColor(COL_DEFAULT);
        // print the gap after the text (not after the last one)
        if (i < r.n - 1) printRepeat(' ', gap);
    }
    // print the right spaces
    printRepeat(' ', right);
    // right border
    boxEnd();
}
// Function to print a two-column line (the block of columns is centered)
// prints two texts side by side (two columns) in the middle of the frame
void boxColumns(const string& a, int colorA, const string& b, int colorB) {
    // width of the first column and the second column
    const int colA = 18, colB = 44;
    // indent = spaces on the left side
    int indent = (BOX_IN - colA - colB) / 2;
    // left border
    boxBegin();
    // print the left spaces
    printRepeat(' ', indent);
    // colour of the first text
    setColor(colorA);
    // print the first text in its column
    cout << padRight(a, colA);
    // colour of the second text
    setColor(colorB);
    // print the second text in its column
    cout << padRight(b, colB);
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the spaces that are left on the right side
    printRepeat(' ', BOX_IN - indent - colA - colB);
    // right border
    boxEnd();
}
// Function to print a heading bar with its own text colour (side = free space left and right of the bar)
// prints a heading bar with its own background and text colours (side = space on the left and right of the bar)
void boxHeading(const string& text, int bg, int fg, int side = 0) {
    // width = the width of the bar
    int width = BOX_IN - 2 * side;
    // left = spaces on the left side of the text
    int left = (width - (int)text.size()) / 2;
    // right = the spaces that are left on the right side
    int right = width - left - (int)text.size();
    // left border
    boxBegin();
    // print the space before the bar
    printRepeat(' ', side);
    // set the background and text colours of the bar
    setBar(bg, fg);
    // print the left spaces
    printRepeat(' ', left);
    // print the text
    cout << text;
    // print the right spaces
    printRepeat(' ', right);
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the space after the bar
    printRepeat(' ', side);
    // right border
    boxEnd();
}

// Function to print small highlighted labels on one centered line (every label is a coloured chip)
// each text is shown as a small coloured label (chip) on one line in the middle of the frame
void boxChipRow(const Row& r, int gap) {
    // total = width of all gaps between the chips
    int total = gap * (r.n - 1);
    // add the length of every text + 2 (one space on each side of the text)
    for (int i = 0; i < r.n; i++) total += (int)r.cell[i].size() + 2;
    // left = spaces on the left side
    int left = (BOX_IN - total) / 2;
    // right = the spaces that are left on the right side
    int right = BOX_IN - left - total;
    // left border
    boxBegin();
    // print the left spaces
    printRepeat(' ', left);
    // go through all chips of the row
    for (int i = 0; i < r.n; i++) {
        // colour of this chip
        setChip(r.color[i]);
        // print the text with one space on each side
        cout << " " << r.cell[i] << " ";
        // back to normal colour
        setColor(COL_DEFAULT);
        // print the gap after the chip (not after the last one)
        if (i < r.n - 1) printRepeat(' ', gap);
    }
    // print the right spaces
    printRepeat(' ', right);
    // right border
    boxEnd();
}
// ---- MAIN MENU TEXT STYLES (only text colours, no background colours) ----
// Function to put a space between the letters ("MENU" -> "M E N U"): looks bigger on the console
// puts a space between the letters
string spaceOut(const string& s) {
    // r will hold the new text
    string r = "";
    // go through the characters
    for (size_t i = 0; i < s.size(); i++) {
        // add the character
        r += s[i];
        // add a space after it, but not after the last character
        if (i + 1 < s.size()) r += ' ';
    // return the new text
    }
    return r;
}
// Function to use the spaced text only if it fits in the given width (otherwise the normal text)
// returns the spaced text only when it is not longer than maxWidth
string spaceIfFits(const string& s, int maxWidth) {
    // t = the text with spaces between the letters
    string t = spaceOut(s);
    // if it fits, return it
    if ((int)t.size() <= maxWidth) return t;
    // otherwise return the normal text
    return s;
}
// Function to print one menu option:  [1]   TITLE   (no background colour)
// All options start at the same column (indent), so the numbers and the titles line up.
// prints one menu line inside the frame: the key, the title and the spaces up to the right border
void boxMenuLine(const string& key, const string& title, int color, int keyColor, int indent, int titleW) {
    // left border
    boxBegin();
    // print the indent
    printRepeat(' ', indent);
    // colour of the key
    setColor(keyColor);
    // print the key inside [ ] and 3 spaces
    cout << "[" << key << "]   ";
    // colour of the title
    setColor(color);
    // print the title and fill it up to titleW characters
    cout << padRight(title, titleW);
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the spaces that are left (6 = the length of the key part "[1]   ")
    printRepeat(' ', BOX_IN - indent - 6 - titleW);
    // right border
    boxEnd();
}

// Function to show a loading bar inside the frame (red -> yellow -> green)
// prints a loading bar inside the frame (animate = false shows it at once)
void boxLoading(bool animate = true) {
    // text before the bar
    const string before = "Initializing security modules  [";
    // number of # characters in the bar
    const int barLength = 30;
    // total = width of the whole line on the screen
    int total = (int)before.size() + barLength + 6;     // 6 = "] 100%"
    // left = spaces on the left side
    int left = (BOX_IN - total) / 2;
    // right = the spaces that are left on the right side
    int right = BOX_IN - left - total;
    // left border
    boxBegin();
    // print the left spaces
    printRepeat(' ', left);
    // white colour for the text
    setColor(COL_WHITE);
    // print the text before the bar
    cout << before;
    // print the bar one # at a time
    for (int i = 0; i < barLength; i++) {
        // the first third of the bar is steel blue
        if (i < barLength / 3) setColor(COL_STEEL);
        // the second third is cyan
        else if (i < 2 * barLength / 3) setColor(COL_CYAN);
        // the last third is white
        else setColor(COL_WHITE);
        // print one # character
        cout << "#";
        // show it on the screen at once
        cout.flush();
        // wait 25 milliseconds, so the bar grows slowly
        if (animate) delayMs(25);
    }
    // white colour for the closing bracket
    setColor(COL_WHITE);
    // print the closing bracket
    cout << "] ";
    // cyan colour for the percentage
    setColor(COL_CYAN);
    // print the percentage
    cout << "100%";
    // back to normal colour
    setColor(COL_DEFAULT);
    // print the right spaces
    printRepeat(' ', right);
    // right border
    boxEnd();
}
// ---- SCREEN 1 : WELCOME SCREEN ----
// Function to draw the welcome screen once (animate = false: no loading animation)
// draws the welcome screen once; animate = false skips the loading animation
void drawWelcomeScreen(bool animate) {
    // NSMS in a clean 6-row block font (one letter = 6 columns, every dot is a solid block)
    // the letters N S M S drawn with # characters (6 rows)
    const char* banner[6] = {
        "#    #  ####  #    #  #### ",
        "##   # #    # ##  ## #    #",
        "# #  # #      # ## # #     ",
        "#  # #  ####  #    #  #### ",
        "#   ##      # #    #      #",
        "#    #  ####  #    #  #### ",
    };
    // cyan on top, steel blue at the bottom
    // colour of every row of the banner
    const int bannerColor[6] = {COL_CYAN, COL_CYAN, COL_CYAN, COL_STEEL, COL_STEEL, COL_STEEL};

    // w = the width of the frame, based on the width of the console window
    int w = getConsoleWidth() - 6;
    // not wider than 84
    if (w > 84) w = 84;
    // not narrower than 74
    if (w < 74) w = 74;
    // set the width of the frame
    setBoxWidth(w);
    // calculate the left margin that puts the frame in the middle
    centerBox();
    // the frame is cyan
    boxColor = COL_CYAN;
    // clear the screen
    clearScreen();
    // top = free rows above the frame (to put it in the middle of the window)
    int top = (getConsoleHeight() - 30) / 2;   // free rows above the screen (vertical centering)
    // not a negative number
    if (top < 0) top = 0;
    // not more than 4 rows
    if (top > 4) top = 4;
    // print the empty rows
    for (int i = 0; i <= top; i++) cout << "\n";
    // top border of the frame
    boxBorder('=');
    // empty line
    boxBlank();
    // bannerW = the width of the longest banner row
    int bannerW = 0;
    // find the longest row
    for (int i = 0; i < 6; i++) if ((int)string(banner[i]).size() > bannerW) bannerW = (int)string(banner[i]).size();
    // print the 6 rows of the banner as coloured blocks
    for (int i = 0; i < 6; i++) boxBlocks(banner[i], bannerW, bannerColor[i]);
    // empty line
    boxBlank();
    // project name
    boxCenter("NETWORK SECURITY MANAGEMENT SYSTEM", COL_WHITE);
    // subtitle
    boxCenter("ATTACK PATH ANALYSIS & RISK MANAGEMENT", COL_CYAN);
    // slogan
    boxCenter("Detect  *  Analyze  *  Protect", COL_GREY);
    // empty line
    boxBlank();
    // thin border line
    boxBorder('-');

    // status will hold the three small labels
    Row status;
    // add the three labels with their colours
    status.add("STATUS: SECURE", COL_CYAN).add("FIREWALL: ACTIVE", COL_STEEL).add("MODE: SIMULATED", COL_WHITE);
    // print the labels on one line
    boxChipRow(status, 3);
    // thin border line
    boxBorder('-');
    // empty line
    boxBlank();

    // degree, semester and course
    boxCenter("BS Cyber Security  |  3rd Semester  |  Data Structures & Algorithms", COL_WHITE);
    // empty line
    boxBlank();
    // heading of the two columns
    boxColumns("MEMBER", COL_CYAN, "MODULE", COL_CYAN);
    // member 1 and the module of this member
    boxColumns("Wadeeda Abassi", COL_WHITE, "Module 1: Device Management & Scan Scheduler", COL_CYAN);
    // member 2 and the module of this member
    boxColumns("Maryam Manzoor", COL_WHITE, "Module 2: Network Topology, Undo & Reports", COL_STEEL);
    // member 3 and the module of this member
    boxColumns("Omaima Zeeshan", COL_WHITE, "Module 3: Attack Path Analysis", COL_CYAN);
    // member 4 and the module of this member
    boxColumns("Hafiza Hina", COL_WHITE, "Module 4: Risk Ranking & Patch Advice", COL_STEEL);
    // empty line
    boxBlank();
    // print the loading bar
    boxLoading(animate);
    // empty line
    boxBlank();
    // bar with the message to press Enter
    boxBar(">>>   PRESS ENTER TO CONTINUE   <<<", COL_CYAN);
    // bottom border of the frame
    boxBorder('=');
}

// Function to show the welcome screen. The window can still be resizing while the program
// starts, so the screen is drawn again (without animation) if the window size changed.
// shows the welcome screen and waits for Enter
void showWelcomeScreen() {
    // save the size of the window
    int usedW = getConsoleWidth(), usedH = getConsoleHeight();
    // draw the screen with the loading animation
    drawWelcomeScreen(true);
    // if the window size changed in the meantime, draw the screen again (without animation)
    if (getConsoleWidth() != usedW || getConsoleHeight() != usedH) drawWelcomeScreen(false);
    // s only receives the Enter key; the text is not used
    string s;
    // wait for Enter; if the input has ended, close the program
    if (!getline(cin, s)) exit(0);
}

// ---- PROJECT INFORMATION ----
// Function to show the project information screen
// shows the project information and lets the user load the demo network
void showProjectInfo() {
    // repeat until the user chooses to go back
    while (true) {
        // clear the screen
        clearScreen();
        // print the title
        printTitle("PROJECT INFORMATION", COL_CYAN);
        // go to the next line
        cout << "\n";
        // width of the columns of the first table
        const int w[2] = {22, 40};
        // print the table heading
        tableHeader(Row().add("Detail").add("Information"), w);
        // project name
        tableRow(Row().add("Project").add("Network Security Management System"), w);
        // subtitle
        tableRow(Row().add("Subtitle").add("Attack Path Analysis and Risk Mgmt"), w);
        // course
        tableRow(Row().add("Course").add("Data Structures and Algorithms"), w);
        // department and semester
        tableRow(Row().add("Department").add("BS Cyber Security, 3rd Semester"), w);
        // university
        tableRow(Row().add("University").add("Riphah International University"), w);
        // teacher
        tableRow(Row().add("Submitted to").add("Ma'am Ishrat"), w);
        // language and IDE
        tableRow(Row().add("Language / IDE").add("C++ (Dev-C++), console based"), w);
        // print the bottom border
        tableLine(w, 2);
        // go to the next line
        cout << "\n";
        // width of the columns of the member table
        const int m[3] = {16, 8, 38};
        // print the table heading
        tableHeader(Row().add("Member").add("Roll No.").add("Module"), m);
        // member 1
        tableRow(Row().add("Wadeeda Abassi").add("74674").add("1: Device Mgmt and Scan Scheduler", COL_CYAN), m);
        // member 2
        tableRow(Row().add("Maryam Manzoor").add("74598").add("2: Topology, Undo and Reports", COL_STEEL), m);
        // member 3
        tableRow(Row().add("Omaima Zeeshan").add("72134").add("3: Attack Path Analysis", COL_CYAN), m);
        // member 4
        tableRow(Row().add("Hafiza Hina").add("74617").add("4: Risk Ranking and Patch Advice", COL_STEEL), m);
        // print the bottom border
        tableLine(m, 3);
        // go to the next line
        cout << "\n";
        // tell the user that the data is simulated
        msgInfo("This system works with SIMULATED devices and connections only.");
        // tell the user that nothing real is scanned
        msgInfo("It does not scan real networks or detect real attacks.");
        // go to the next line
        cout << "\n";
        // option 1
        menuItem("1", "Load the demo network");
        // option 0 goes back to the main menu
        menuItem("0", "BACK TO MAIN MENU");
        // go to the next line
        cout << "\n";
        // read the choice (0 or 1)
        int c = readInt("  Select an option : ", 0, 1);
        // 0 leaves this screen
        if (c == 0) return;
        // go to the next line
        cout << "\n";
        // if there is already a network, the user must confirm
        if (devCount > 0) {
            // warn the user that the old network will be replaced
            msgWarn("This will replace the current network.");
            // if the user says no, cancel and show the screen again
            if (!readYesNo("  Continue? (y/n) : ")) { msgInfo("Cancelled."); pauseScreen(); continue; }
        }
        // load the demo network
        loadDemoNetwork();
        // print a green label
        printTag("SYSTEM INITIALIZED", COL_GREEN);
        // go to the next line
        cout << "\n";
        // show the success message
        msgOk("Demo network loaded: 7 devices, 7 connections and 2 attack scenarios.");
        // wait for Enter, then show the screen again
        pauseScreen();
    }
}
// Function to load the demo network from the main menu
// loads the demo network from the main menu
void loadDemoFromMenu() {
    // clear the screen
    clearScreen();
    // print the title
    printTitle("LOAD DEMO NETWORK", COL_CYAN);
    // go to the next line
    cout << "\n";
    // tell the user what the demo network has
    msgInfo("The demo network has 7 devices, 7 connections and 2 attack scenarios.");
    // if there is already a network, the user must confirm
    if (devCount > 0) {
        // warn the user that the old network will be replaced
        msgWarn("This will replace the current network.");
        // if the user says no, cancel and go back
        if (!readYesNo("  Continue? (y/n) : ")) { msgInfo("Cancelled."); pauseScreen(); return; }
    }
    // load the demo network
    loadDemoNetwork();
    // go to the next line
    cout << "\n";
    // print a green label
    printTag("SYSTEM INITIALIZED", COL_GREEN);
    // go to the next line
    cout << "\n";
    // show the success message
    msgOk("Demo network loaded successfully!");
    // wait for Enter, then go back to the main menu
    pauseScreen();
}
// ---- SCREEN 2 : MAIN MENU ----
// Function to show the main menu (everything is centered; only the status labels have a background)
// draws the main menu (it shows the live status of the network)
void drawMainMenu() {
    // w = the width of the frame, based on the width of the console window
    int w = getConsoleWidth() - 6;           // use the width of the window (broad look)
    // not wider than 110
    if (w > 110) w = 110;
    // not narrower than 74
    if (w < 74) w = 74;
    // set the width of the frame
    setBoxWidth(w);
    // calculate the left margin that puts the frame in the middle
    centerBox();
    // the frame is cyan
    boxColor = COL_CYAN;
    // clear the screen
    clearScreen();
    // top = free rows above the frame (to put it in the middle of the window)
    int top = (getConsoleHeight() - 27) / 2;       // free rows above the screen (vertical centering)
    // at least 1 row
    if (top < 1) top = 1;
    // print the empty rows
    for (int i = 0; i < top; i++) cout << "\n";
    // top border of the frame
    boxBorder('=');
    // project name (with spaces between the letters if there is enough room)
    boxCenter(spaceIfFits("NETWORK SECURITY MANAGEMENT SYSTEM", BOX_IN - 4), COL_WHITE);
    // subtitle (with spaces between the letters if there is enough room)
    boxCenter(spaceIfFits("ATTACK PATH ANALYSIS & RISK MANAGEMENT", BOX_IN - 4), COL_CYAN);
    // thin border line
    boxBorder('-');
    // empty line
    boxBlank();
    // heading: normal text with spaced letters (no background colour)
    // print the heading: <<< M A I N   M E N U >>>
    boxCenterRow(Row().add("<<<", COL_CYAN).add("M A I N   M E N U", COL_WHITE).add(">>>", COL_CYAN), 3);
    // empty line
    boxBlank();
    // thin border line
    boxBorder('-');
    // empty line
    boxBlank();

    // live status of the network (the only labels that keep a background colour)
    // status will hold the labels of the live status
    Row status;
    // number of devices
    status.add("DEVICES: " + itos(devCount), COL_SILVER)
          .add("CONNECTIONS: " + itos(countLinks()), COL_SILVER)
          .add("UNDO STEPS: " + itos(undoDeque.size()), COL_SILVER);
    // if there are no devices, show a red label
    if (devCount == 0) status.add("NETWORK: EMPTY", COL_RED);
    // otherwise show a cyan label
    else status.add("NETWORK: READY", COL_CYAN);
    // print the labels on one line
    boxChipRow(status, 3);
    // if the network is empty, show a tip; otherwise an empty line
    if (devCount == 0) boxCenter("TIP: no network loaded yet - choose [5] to load the demo", COL_CYAN);
    else boxBlank();
    // thin border line
    boxBorder('-');
    // empty line
    boxBlank();

    // menu options: letters are spaced out when the window is wide enough
    // longest = the length of the longest option title
    const int longest = 36;                                   // longest option title
    // spaced = true when the window is wide enough to put spaces between the letters
    bool spaced = (BOX_IN >= 2 * longest - 1 + 6 + 4);
    // titleW = width of the title column
    int titleW = spaced ? 2 * longest - 1 : longest;
    // indent = spaces on the left side, so the whole list is in the middle
    int indent = (BOX_IN - (6 + titleW)) / 2;                // the whole list sits in the middle

    // title of option 1
    string t1 = "DEVICE MANAGEMENT & SCAN SCHEDULER";
    // title of option 2
    string t2 = "NETWORK TOPOLOGY, UNDO & REPORTS";
    // title of option 3
    string t3 = "ATTACK PATH ANALYSIS";
    // title of option 4
    string t4 = "RISK RANKING & PATCH RECOMMENDATIONS";
    // title of option 5
    string t5 = "LOAD DEMO NETWORK (SAMPLE DATA)";
    // title of option 6
    string t6 = "VIEW PROJECT INFORMATION";
    // title of option 7
    string t7 = "EXIT SYSTEM";
    // if there is enough room, put spaces between the letters of every title
    if (spaced) {
        // spaced titles of options 1 to 4
        t1 = spaceOut(t1); t2 = spaceOut(t2); t3 = spaceOut(t3); t4 = spaceOut(t4);
        t5 = spaceOut(t5); t6 = spaceOut(t6); t7 = spaceOut(t7);
    }
    // option 1 (Module 1)
    boxMenuLine("1", t1, COL_STEEL, COL_CYAN, indent, titleW);
    // option 2 (Module 2)
    boxMenuLine("2", t2, COL_STEEL, COL_CYAN, indent, titleW);
    // option 3 (Module 3)
    boxMenuLine("3", t3, COL_STEEL, COL_CYAN, indent, titleW);
    // option 4 (Module 4)
    boxMenuLine("4", t4, COL_STEEL, COL_CYAN, indent, titleW);
    // empty line
    boxBlank();
    // option 5 (demo network)
    boxMenuLine("5", t5, COL_SILVER, COL_CYAN, indent, titleW);
    // option 6 (project information)
    boxMenuLine("6", t6, COL_SILVER, COL_CYAN, indent, titleW);
    // empty line
    boxBlank();
    // option 7 (exit) in red
    boxMenuLine("7", t7, COL_RED, COL_RED, indent, titleW);
    // empty line
    boxBlank();
    // bottom border of the frame
    boxBorder('=');
    // go to the next line
    cout << "\n";
}

// Function to show the goodbye screen
// shows the goodbye screen
void showGoodbyeScreen() {
    // set the width of the frame
    setBoxWidth(74);
    // calculate the left margin that puts the frame in the middle
    centerBox();
    // the frame is red
    boxColor = COL_RED;
    // clear the screen
    clearScreen();
    // go to the next line
    cout << "\n";
    // top border of the frame
    boxBorder('=');
    // empty line
    boxBlank();
    // thank you message
    boxCenter("THANK YOU FOR USING NSMS", COL_WHITE);
    // short message
    boxCenter("STAY SECURE!", COL_YELLOW);
    // empty line
    boxBlank();
    // red bar with the shutdown message
    boxBar("[ SYSTEM SHUTDOWN ]", COL_RED);
    // bottom border of the frame
    boxBorder('=');
    // set the frame colour back to cyan
    boxColor = COL_CYAN;
    // wait for Enter
    pauseScreen();
}
// Function to run the main menu
// runs the main menu again and again until the user chooses Exit
void mainMenu() {
    // repeat until the user exits
    while (true) {
        // draw the main menu
        drawMainMenu();
        // read the choice (1 to 7); the prompt starts at the same column as the frame
        int c = readInt(string(boxMargin + 2, ' ') + "Select an option [1-7] : ", 1, 7);
        // call the function that belongs to the chosen option
        switch (c) {
            // open Module 1
            case 1: module1Menu(); break;
            // open Module 2
            case 2: module2Menu(); break;
            // open Module 3
            case 3: module3Menu(); break;
            // open Module 4
            case 4: module4Menu(); break;
            // load the demo network
            case 5: loadDemoFromMenu(); break;
            // show the project information
            case 6: showProjectInfo(); break;
            // show the goodbye screen and leave the main menu, so the program ends
            case 7: showGoodbyeScreen(); return;
        }
    }
}
// ---- PROGRAM START: welcome screen, then straight to the main menu ----
// the program starts here
int main() {
// the next line is used only on Windows
#ifdef _WIN32
    // set the title of the console window
    system("title Network Security Management System");
#endif
    // show the welcome screen
    showWelcomeScreen();
    loadDemoNetwork();      // start with a ready network so the menu looks alive
    // show the main menu
    mainMenu();
    // 0 means that the program ended without errors
    return 0;
}
