
#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <iostream>
#include <chrono>
#include <thread>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <bitset>
#include "rang.hpp"

#define GM_EXPAND_MSG               11
#define GM_DEFEAT_MSG               12
#define GM_WON_MSG                  13
#define GM_STARTED_MSG              14
#define GM_CONTINIUE_MSG            15
#define GM_MENUENTRY_MSG            16
#define GM_INMENU_MSG               17
#define GM_UPDATE_MSG               18
#define GM_DELETE_MSG               19
#define GM_ASK_MSG                  40

#define MSG_GOOD                    20
#define MSG_END                     21
#define MSG_FAILED                  22

#define EMPTY                       0

#define ERR_CODE_INVALID_ARGUMENT   101
#define ERR_CODE_NO_ARGUMENTS       102
#define ERR_CODE_UNKNOWN            103
#define ERR_CODE_PTRNULL            104
#define ERR_CODE_EXCEPTION          105

#define DF_EASY                     31
#define DF_NORMAL                   32
#define DF_HARD                     33
#define DF_CUSTOM                   34

struct                      coordinate_3D;
struct                      coordinate_2D;
class                       gmMsg;
class                       cell;

typedef     gmMsg* GM_MSG;
typedef     int             MSG_CODE;
typedef     int             GAME_MSG;
typedef     coordinate_2D   XY;


enum                        state;

//TYPES                                                 //FUNCTIONS
bool                                                    CheckMsg(GM_MSG message);
int                                                     GameProc(GM_MSG message, std::map<XY, cell>& cells);
std::vector<std::string>                                ReadLineAndGetVector(std::string target);
void                                                    perfect_print(std::string target_str, int time = 20, char end_s = '\n', rang::bg bg = rang::bg::reset, rang::fg fg = rang::fg::reset);
bool                                                    CheckMsg(GM_MSG message);
void                                                    sendMessage(GM_MSG message, GAME_MSG gm);
void                                                    sendCodeMessage(GM_MSG message, MSG_CODE tmc);
void                                                    sendErrorMessage(GM_MSG message, MSG_CODE emc);
GM_MSG                                                  newMSG();
void                                                    deleteCell(std::map<XY, cell*>& cells);
void                                                    showError(GM_MSG message);
void                                                    UpdateCells(GM_MSG message, std::map<XY, cell*>& cells, bool openAll);


//GLOBAL VARIABLES
int                                                     width = 10;
int                                                     height = 10;
int                                                     difficulty = DF_CUSTOM;
int                                                     count_of_bombs = 10;
bool                                                    bomb_Percent = TRUE;
GM_MSG                                                  msg = nullptr;
std::chrono::time_point<std::chrono::steady_clock>      timer_start;
std::chrono::time_point<std::chrono::steady_clock>      timer_end;
std::chrono::time_point<std::chrono::steady_clock>      timer_now;



//CLASSES

class gmMsg
{
public:

    int             what();
    int             mesg;
    int             mc;
    int             error_code;
    char* ch_ex[8];
    gmMsg(int A, int B);
protected:
};
class cell
{
public:

    cell(GM_MSG message, int posx, int posy, std::map<XY, cell*>* cells);
    //~cell();
    //TYPES                                 //MEMBER FUNCTIONS
    void                                    expand(std::map<XY, cell*>* cells);
    int                                     bomb_counter(std::map<XY, cell*>* cells);
    int                                     get_bombs_();
    void                                    opened(std::map<XY, cell*>* cells, bool checkBomb);
    bool                                    is_bomb();
    bool                                    fn_is_opened();
    bool                                    fn_is_flag();
    void                                    place_flag();
    void                                    set_bomb();
    cell* get_cell_ptr();
    void                                    opened(bool checkBomb);
    void                                    opened(std::map<XY, cell*>* cells, int x, int y);
    std::map<XY, cell*>* get_cells_ptr();
    std::string states[4] = {
        "[ ]",
        "[*]",
        "[#]",
        "[@]"
    };
    std::string num_bombs[9] = {
        "[0]",
        "[1]",
        "[2]",
        "[3]",
        "[4]",
        "[5]",
        "[6]",
        "[7]",
        "[8]"
    };
protected:
    int                                     x_;
    int                                     y_;
    std::map<XY, cell*>* cells_ = nullptr;
    GM_MSG                                  msg_ = nullptr;
    bool                                    bomb_ = false;
    bool                                    is_opened_ = false;
    bool                                    flag = false;
    int                                     bombs_ = 0;
};
//STRUCTURES
struct coordinate_2D
{
    int x; // (2^10) 0 - 1023
    int y; // (2^10) 0 - 1023 

    bool operator<(const coordinate_2D& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};
struct short_coordinate_2D
{
    unsigned int x : 10; // (2^10) 0 - 1023
    unsigned int y : 10; // (2^10) 0 - 1023 

    bool operator<(const short_coordinate_2D& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};
struct coordinate_3D
{
    short int x : 10; // (2^10) 0 - 1023 
    short int y : 10; // (2^10) 0 - 1023 
    short int z : 10; // (2^10) 0 - 1023 
};

//ENUMS

enum state
{
    HIDDEN = 0,
    FLAG = 1,
    NO_BOMBS = 2,
    BOMB = 3
};
//FUNCTIONS
void deleteCell(std::map<XY, cell*>& cells)
{
    for (int y = 1; y <= height; y++)
    {
        for (int x = 1; x <= width; x++)
        {
            if (cells[{x, y}] == nullptr)
            {
                continue;
            }
            delete cells[{x, y}];
            cells[{x, y}] = nullptr;
            cells.erase({ x, y });
        }
    }
    cells.clear();
    std::cout << std::endl;
}
cell* cell::get_cell_ptr()
{
    return this;
}
std::map<XY, cell*>* cell::get_cells_ptr()
{
    return cells_;
}
int cell::get_bombs_()
{
    return bombs_;
}
void cell::opened(std::map<XY, cell*>* cells, bool checkBomb = true)
{
    if (!(is_opened_ == true))
    {
        is_opened_ = true;
        if (bomb_ && !checkBomb)
        {
            is_opened_ = false;
        }
        if (bomb_ && checkBomb)

        {

            sendMessage(msg_, GM_DEFEAT_MSG);
            return;
        }
        if (!bomb_ && bombs_ == EMPTY)
        {
            expand(cells_);
        }
    }

    else
    {
        return;
    }
}
void cell::opened(bool checkBomb = true)
{

    if (!(is_opened_ == true))
    {
        is_opened_ = true;
        if (bomb_ && !checkBomb)
        {
            is_opened_ = false;
        }
        if (bomb_ && checkBomb)

        {

            sendMessage(msg_, GM_DEFEAT_MSG);
            return;
        }
        if (!bomb_ && bombs_ == EMPTY)
        {
            expand(cells_);
        }
    }

    else
    {
        return;
    }
}
void cell::opened(std::map<XY, cell*>* cells, int x, int y)
{
    if (!(cells->at({ x, y })->fn_is_opened() == true))
    {
        cells->at({ x, y })->is_opened_ = true;
        if (cells->at({ x, y })->bomb_)
        {
            sendMessage(msg_, GM_DEFEAT_MSG);
            return;
        }
        else if (cells->at({ x, y })->bombs_ == EMPTY)
        {
            expand(cells);
        }
    }
    else
    {
        return;
    }

}
cell::cell(GM_MSG message, int posx, int posy, std::map<XY, cell*>* cells)
    : msg_(message), x_(posx), y_(posy), cells_(cells)
{
    flag = false;
    bombs_ = 0;
    is_opened_ = false;
}
bool cell::fn_is_opened()
{
    return is_opened_;
}
void cell::place_flag()
{
    if (flag)
        flag = false;
    else
        flag = true;
}
bool cell::fn_is_flag()
{
    return flag;
}
int cell::bomb_counter(std::map<XY, cell*>* cells)
{
    bombs_ = 0;
    std::vector<cell*> hj;
    std::map<XY, cell*>& cells_ptr = *cells_;
    /*
    - - -
    - * 0
    - 0 0
    */
    if ((x_ - 1) < 1 && (y_ - 1) < 1)
    {
        hj.push_back(cells_ptr[{ (x_ + 1), y_ }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);
    }
    /*
    - 0 0
    - * 0
    - - -
    */
    else if ((x_ - 1) < 1 && (y_ + 1) > height)
    {
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);

    }
    /*
    0 0 -
    0 * -
    - - -
    */
    else if ((x_ + 1) > width && (y_ + 1) > height)
    {
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), y_ }]);
    }
    /*
    - - -
    0 * -
    0 0 -
    */
    else if ((x_ + 1) > width && (y_ - 1) < 1)
    {
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), y_ }]);
    }
    /*
    - - -
    - 0 0
    - * 0
    - 0 0
    */
    else if ((x_ - 1) < 1 && ((y_ - 1) >= 1 && (y_ + 1) <= height))
    {

        hj.push_back(cells_ptr[{ x_, (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ + 1), y_ }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);
    }
    /*
    - - -
    0 * 0
    0 0 0
    */
    else if (((x_ - 1) >= 1 && (x_ + 1) <= width) && (y_ - 1) < 1)
    {
        hj.push_back(cells_ptr[{ (x_ + 1), y_ }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), y_ }]);

    }
    /*
    - - -
    - 0 0 0
    - 0 * 0
    - 0 0 0
    */
    else if (((x_ - 1) >= 1 && (x_ + 1) <= width) && ((y_ - 1) >= 1 && (y_ + 1) <= height))
    {
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ + 1), y_ }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), y_ }]);

    }
    /*
   - - -
   0 0 -
   0 * -
   0 0 -
   */
    else if ((x_ + 1) > width && ((y_ - 1) >= 1 && (y_ + 1) <= height))
    {
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ + 1) }]);
        hj.push_back(cells_ptr[{ (x_ - 1), y_ }]);
    }
    /*
    0 0 0
    0 * 0
    - - -
    */
    else if (((x_ - 1) >= 1 && (x_ + 1) <= width) >= 1 && (y_ + 1) > height)
    {
        hj.push_back(cells_ptr[{ (x_ - 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ x_, (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ + 1), (y_ - 1) }]);
        hj.push_back(cells_ptr[{ (x_ + 1), y_ }]);
        hj.push_back(cells_ptr[{ (x_ - 1), y_ }]);
    }

    for (const auto i : hj)
    {
        if (i == nullptr)
        {
            continue;
        }
        if (i->is_bomb())
        {
            bombs_++;
        }
    }

    return bombs_;
}
bool cell::is_bomb()
{
    return bomb_;
}
void cell::set_bomb()
{
    bomb_ = true;
}
void cell::expand(std::map<XY, cell*>* cells)
{
    std::map<XY, cell*>& cells_ptr = *cells_;
    if (cells == nullptr)
    {
        //return;
    }

    /*
    - - -
    - * 0
    - 0 0
    */
    if ((x_ - 1) < 1 && (y_ - 1) < 1)
    {

        cells_ptr[{ (x_ + 1), y_ }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ + 1) }]->opened(&cells_ptr);

    }
    /*
    - 0 0
    - * 0
    - - -
    */
    else if ((x_ - 1) < 1 && (y_ + 1) > height)
    {
        cells_ptr[{ x_, (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), y_ }]->opened(&cells_ptr);
    }
    /*
    0 0 -
    0 * -
    - - -
    */
    else if ((x_ + 1) > width && (y_ + 1) > height)
    {
        cells_ptr[{ (x_ - 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), y_ }]->opened(&cells_ptr);
    }
    /*
    - - -
    0 * -
    0 0 -
    */
    else if ((x_ + 1) > width && (y_ - 1) < 1)
    {
        cells_ptr[{ x_, (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), y_ }]->opened(&cells_ptr);
    }
    /*
    - - -
    - 0 0
    - * 0
    - 0 0
    */
    else if ((x_ - 1) < 1 && ((y_ - 1) >= 1 && (y_ + 1) <= height))
    {


        cells_ptr[{ x_, (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), y_ }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ + 1) }]->opened(&cells_ptr);
    }
    /*
    - - -
    0 * 0
    0 0 0
    */
    else if (((x_ - 1) >= 1 && (x_ + 1) <= width) && (y_ - 1) < 1)
    {

        cells_ptr[{ (x_ + 1), y_ }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), y_ }]->opened(&cells_ptr);

    }
    /*
    - - -
    - 0 0 0
    - 0 * 0
    - 0 0 0
    */
    else if (((x_ - 1) >= 1 && (x_ + 1) <= width) && ((y_ - 1) >= 1 && (y_ + 1) <= height))
    {
        cells_ptr[{ (x_ - 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), y_ }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), y_ }]->opened(&cells_ptr);

    }
    /*
   - - -
   0 0 -
   0 * -
   0 0 -
   */
    else if ((x_ + 1) > width && ((y_ - 1) >= 1 && (y_ + 1) <= height))
    {
        cells_ptr[{ (x_ - 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), (y_ + 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), y_ }]->opened(&cells_ptr);
    }
    /*
    0 0 0
    0 * 0
    - - -
    */
    else if (((x_ - 1) >= 1 && (x_ + 1) <= width) >= 1 && (y_ + 1) > height)
    {
        cells_ptr[{ (x_ - 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ x_, (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), (y_ - 1) }]->opened(&cells_ptr);
        cells_ptr[{ (x_ + 1), y_ }]->opened(&cells_ptr);
        cells_ptr[{ (x_ - 1), y_ }]->opened(&cells_ptr);
    }

}

void UpdateCells(GM_MSG message, std::map<XY, cell*>& cells, bool openAll = false)
{
    system("cls");
    std::cout << "  ";
    for (int x = 1; x <= width; x++)
    {
        //std::cout << " " << x << " ";
    }
    std::cout << std::endl;
    bool No_not_opened_cells = true;
    int* flags = new int(0);
    if (openAll)
    {
        std::cout << "   ";
        for (int x = 1; x <= width; x++)
        {
            std::cout.setf(std::cout.left);
            std::cout.width(3);
            std::cout.fill(' ');
            std::cout << x;
        }
        std::cout << std::endl;
        for (int y = 1; y <= height; y++)
        {
            std::cout.width(3);
            std::cout.fill(' ');
            std::cout << y;
            for (int x = 1; x <= width; x++)
            {
                if (true)
                {
                    if (cells[{x, y}]->is_bomb())
                    {
                        std::cout << cells[{x, y}]->states[state::BOMB];

                    }
                    else
                    {
                        if (cells[{x, y}]->bomb_counter(&cells) == 0)
                        {
                            std::cout << cells[{x, y}]->states[state::NO_BOMBS];
                        }
                        else
                        {
                            std::cout << cells[{x, y}]->num_bombs[cells[{x, y}]->get_bombs_()]; //
                        }
                    }

                }
                else if (cells[{x, y}]->fn_is_flag())
                {
                    std::cout << cells[{x, y}]->states[state::FLAG];
                }
                else
                {
                    std::cout << cells[{x, y}]->states[state::HIDDEN];
                }

            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
    else
    {
        std::cout << "   ";
        for (int x = 1; x <= width; x++)
        {
            std::cout.setf(std::cout.left);
            std::cout.width(3);
            std::cout.fill(' ');
            std::cout << x;
        }
        std::cout << std::endl;

        for (int y = 1; y <= height; y++)
        {
            std::cout.setf(std::cout.left);
            std::cout.width(3);
            std::cout.fill(' ');
            std::cout << y;
            for (int x = 1; x <= width; x++)
            {

                if (!(cells[{x, y}]->fn_is_opened()) && !(cells[{x, y}]->is_bomb()))
                {
                    No_not_opened_cells = false;
                }
                if (cells[{x, y}]->fn_is_opened() == true) //!!!!!!!!!!!!!!!!!!!
                {

                    if (cells[{x, y}]->is_bomb())
                    {
                        std::cout << cells[{x, y}]->states[state::BOMB];

                    }
                    else
                    {
                        if (cells[{x, y}]->bomb_counter(&cells) == 0)
                        {
                            std::cout << cells[{x, y}]->states[state::NO_BOMBS];
                        }
                        else
                        {
                            std::cout << cells[{x, y}]->num_bombs[cells[{x, y}]->get_bombs_()]; //
                        }
                    }

                }
                else if (cells[{x, y}]->fn_is_flag())
                {
                    *flags += 1;
                    std::cout << cells[{x, y}]->states[state::FLAG];
                }
                else
                {
                    std::cout << cells[{x, y}]->states[state::HIDDEN];
                }

            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
        if (No_not_opened_cells)
        {
            sendMessage(message, GM_WON_MSG);
        }
        else
        {
            sendMessage(message, GM_CONTINIUE_MSG);
        }
    }


    using namespace std::literals;
    timer_now = std::chrono::steady_clock::now();
    std::cout << "---|   INFO   |--------------------------" << std::endl;
    std::cout << std::endl;
    std::cout << rang::fg::yellow << "Timer: " << rang::fg::reset << (timer_now - timer_start) / 1s << " seconds" << std::endl;
    std::cout << rang::fg::yellow << "Flags: " << rang::fg::reset << *flags << std::endl;
    std::cout << std::endl;
    std::cout << "---|   COMMANDS   |--------------------------" << std::endl;
    std::cout << std::endl;
    std::cout << "flag [x] [y] - place flag" << std::endl;
    std::cout << "open [x] [y] - open cell" << std::endl;
    //std::cout << "clear - remove all flags" << std::endl;
    std::cout << "stop - stop game" << std::endl;
    delete flags;
    flags = nullptr;
}
gmMsg::gmMsg(int A, int B)
{
    mesg = A;
    mc = B;
    error_code = 0;
}
void showError(GM_MSG message)
{
    int err_cd = message->error_code;
    system("cls");
    std::cerr << "The programm has been crashed with error! CODE: " << err_cd << std::endl;

    switch (err_cd)
    {
    case ERR_CODE_UNKNOWN:
        std::cerr << "\tUnknown error..." << std::endl;
        break;
    case ERR_CODE_NO_ARGUMENTS:
        std::cerr << "\tNo arguments..." << std::endl;
        break;
    case ERR_CODE_INVALID_ARGUMENT:
        std::cerr << "\tInvalid argument..." << std::endl;
        break;
    case ERR_CODE_EXCEPTION:
        std::cerr << "\tException has called:" << std::endl;
        std::cerr << "\t\t|" << std::endl;
        message->ch_ex[1] = (char*)"test (not error)";
        for (int i = 0; !(message->ch_ex[i] == nullptr || sizeof(message->ch_ex[i]) < 1); i++)
        {
            try
            {
                std::cerr << "\t\t|--> " << (const char*)message->ch_ex[i] << std::endl;
            }
            catch (const std::ostream& e)
            {
                std::cerr << "\t\t|--> " << "CATCH (std::ostream&): something went wrong" << std::endl;
            }
            catch (const std::exception& ex)
            {
                std::cerr << "\t\t|--> " << "CATCH (std::exception&): something went wrong" << std::endl;
            }
        }
        break;
    default:
        std::cerr << "\tNo information about this error..." << std::endl;
        break;
    }
    std::cerr << "Press \"Enter\" >> ";
    std::cin.ignore();
}
int gmMsg::what()
{
    return mesg;
}
void sendCodeMessage(
    GM_MSG message,
    MSG_CODE tmc)
{
    message->mc = tmc;
}
GM_MSG newMSG()
{
    return new gmMsg(NULL, NULL);
}
void sendErrorMessage(GM_MSG message, MSG_CODE emc)
{
    message->error_code = emc;
}
std::vector<std::string> ReadLineAndGetVector(std::string target)
{
    std::vector<std::string> x;
    std::string line;
    for (const auto& i : target)
    {
        if (i == ' ' || i == '\0')
        {
            x.push_back(line);
            line = "";
        }
        else
        {
            line += i;
        }
    }
    if (!(line.empty()))
        x.push_back(line);
    return x;
}
void perfect_print(
    std::string target_str,
    const int time,
    char end_s,
    rang::bg bg,
    rang::fg fg)
{
    for (const auto& i : target_str)
    {
        std::cout << bg << fg << i;
        std::this_thread::sleep_for(std::chrono::milliseconds(time));
    }
    std::cout << rang::bg::reset;
    std::cout << rang::fg::reset;
    std::cout << end_s;
}
bool CheckMsg(GM_MSG message)
{
    switch (message->mc)
    {
    case MSG_GOOD:
        return true;
    case MSG_END:
        return false;
    case MSG_FAILED:
        return false;
    }
}
void sendMessage(
    GM_MSG message,
    GAME_MSG gm)
{
    message->mesg = gm;
}
int H_rand()
{
    std::random_device                                      rd;
    std::mt19937                                            gen(rd());
    std::uniform_int_distribution<>  height_dist(1, height);
    return height_dist(gen);
}
int W_rand()
{
    std::random_device                                      rd;
    std::mt19937                                            gen(rd());
    std::uniform_int_distribution<>  width_dist(1, width);
    return width_dist(gen);
}
int GameProc(GM_MSG message, std::map<XY, cell*>& cells)
{
    std::vector<std::string> f;
    std::map<XY, cell*>* cells_ptr = &cells;
    //std::uniform_int_distribution<>                         width_dist(1, *(&width));
    //std::uniform_int_distribution<>                         height_dist(1, *(&height));

    switch (message->mesg)
    {
    case GM_DELETE_MSG:
        if (!CheckMsg(message))
        {
            //return NULL;
        }
        if (&cells == nullptr)
        {
            sendErrorMessage(message, ERR_CODE_PTRNULL);
            sendCodeMessage(message, MSG_FAILED);
            return NULL;
        }
        deleteCell(cells);

        break;
    case GM_STARTED_MSG:
        //cells_ptr = new std::map<std::pair<int, int>, cell*>;
        if (cells_ptr == nullptr)
        {
            //cells_ptr = new std::map<std::pair<int, int>, cell*>;
        }
        switch (difficulty)
        {
        case DF_EASY:
            width = 10;
            height = 10;
            count_of_bombs = ((10 * 10) / 100) * 15;
            break;
        case DF_NORMAL:
            width = 32;
            height = 32;
            count_of_bombs = ((32 * 32) / 100) * 20;
            break;
        case DF_HARD:
            width = 64;
            height = 64;
            count_of_bombs = ((64 * 64) / 100) * 20;
            break;
        case DF_CUSTOM:
            bomb_Percent
                ?
                count_of_bombs = (((width * height) / 100) * count_of_bombs)
                :
                count_of_bombs = count_of_bombs;
            break;
        default:
            sendErrorMessage(message, ERR_CODE_INVALID_ARGUMENT);
            sendCodeMessage(message, MSG_FAILED);
            return MSG_FAILED;
        }

        for (int y = 1; y <= height; y++)
        {
            for (int x = 1; x <= width; x++)
            {
                cells[{ x, y }] = new cell(message, x, y, &cells);

            }
        }

        for (int i = 0; i < count_of_bombs; i++)
        {
            int rand_wd = W_rand();
            int rand_hd = H_rand();
            while (cells[{rand_wd, rand_hd}]->is_bomb())
            {
                rand_wd = W_rand();
                rand_hd = H_rand();
            }
            cells[{ rand_wd, rand_hd }]->set_bomb(); //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        }

        for (int y = 1; y <= height; y++)
        {
            for (int x = 1; x <= width; x++)
            {
                cells[{x, y}]->bomb_counter(&cells);
            }
        }
        for (int y = 1; y <= height; y++)
        {
            for (int x = 1; x <= width; x++)
            {
                //cells.at({ x, y })->opened(false);
            }
        }
        timer_start = std::chrono::steady_clock::now();
        sendMessage(message, GM_UPDATE_MSG);
        return MSG_GOOD;
    case GM_DEFEAT_MSG:
        //system("cls");
        UpdateCells(message, cells, true);
        std::cout << rang::bg::red << rang::fg::black << "defeat" << rang::fg::reset << rang::bg::reset << std::endl;
        deleteCell(cells);
        sendMessage(message, GM_ASK_MSG);
        sendCodeMessage(message, MSG_GOOD);
        return MSG_END;
    case GM_EXPAND_MSG:
        return MSG_GOOD;
    case GM_WON_MSG:
        UpdateCells(message, cells, true);
        std::cout << rang::bg::green << rang::fg::black << "You win" << rang::fg::reset << rang::bg::reset << std::endl;
        deleteCell(cells);
        sendMessage(message, GM_ASK_MSG);
        sendCodeMessage(message, MSG_GOOD);;
        return MSG_END;
    case GM_ASK_MSG:
        char gbuffer[124];

        std::cout << "Do you want restart this game? [Y/N/Q] (Y - yes, N - no, Q - quit) >>>";
        std::cin.getline(gbuffer, sizeof(gbuffer));
        f = ReadLineAndGetVector(gbuffer);
        try
        {
            if (f.size() < 1)
            {
                sendErrorMessage(message, ERR_CODE_NO_ARGUMENTS);
                sendCodeMessage(message, MSG_FAILED);
                return MSG_FAILED;
            }
            if (f[0] == "Y" || f[0] == "y")
            {
                sendMessage(message, GM_STARTED_MSG);
                sendCodeMessage(message, MSG_GOOD);
            }
            else if (f[0] == "N" || f[0] == "n")
            {
                sendMessage(message, GM_INMENU_MSG);
                sendCodeMessage(message, MSG_GOOD);
            }
            else if (f[0] == "Q" || f[0] == "q")
            {
                sendCodeMessage(message, MSG_END);
            }
        }
        catch (const std::exception& ex)
        {
            ;
        }
        //sendMessage(message, GM_UPDATE_MSG);
        return MSG_GOOD;
    case GM_CONTINIUE_MSG:
        char buffer[124];

        std::cout << ">>> ";
        std::cin.getline(buffer, sizeof(buffer));
        f = ReadLineAndGetVector(buffer);
        try
        {
            if (f.size() < 1)
            {
                sendErrorMessage(message, ERR_CODE_NO_ARGUMENTS);
                sendCodeMessage(message, MSG_FAILED);
                return MSG_FAILED;
            }
            if (f[0] == "stop")
            {
                deleteCell(cells);
                sendMessage(message, GM_INMENU_MSG);
                return NULL;
            }
            else if (f[0] == "flag")
            {
                if (f.size() < 3)
                {
                    sendErrorMessage(message, ERR_CODE_NO_ARGUMENTS);
                    sendCodeMessage(message, MSG_FAILED);
                    return MSG_FAILED;
                }
                else
                {
                    cells[{std::stoi(f[1]), std::stoi(f[2]) }]->place_flag();
                }
            }
            else if (f[0] == "open")
            {
                if (f.size() < 3)
                {
                    sendErrorMessage(message, ERR_CODE_NO_ARGUMENTS);
                    sendCodeMessage(message, MSG_FAILED);
                    return MSG_FAILED;
                }
                else
                {
                    if (cells[{std::stoi(f[1]), std::stoi(f[2]) }]->is_bomb())
                    {
                        sendMessage(message, GM_DEFEAT_MSG);
                        return MSG_GOOD;
                    }
                    cells[{std::stoi(f[1]), std::stoi(f[2]) }]->opened();
                }
            }
        }
        catch (const std::exception& ex)
        {
            sendErrorMessage(message, ERR_CODE_EXCEPTION);
            message->ch_ex[0] = (char*)ex.what();
            sendCodeMessage(message, MSG_FAILED);
            return MSG_FAILED;
        }
        sendMessage(message, GM_UPDATE_MSG);
        return MSG_GOOD;
    case GM_UPDATE_MSG:

        UpdateCells(message, cells);


        return MSG_GOOD;
    case GM_INMENU_MSG:
        system("cls");
        char fbuffer[124];
        perfect_print("-----------------------MENU-----------------------", 5);
        perfect_print("HELP", 5, ' ', rang::bg::blue); perfect_print("(write \"help\")", 5, ' '); perfect_print("\tSTART\t", 5, ' ', rang::bg::green); perfect_print("CHANGE DIFFICULTY", 5, '\n', rang::bg::gray, rang::fg::red);
        perfect_print(">>>", 5, ' ');
        std::cin.getline(fbuffer, sizeof(fbuffer));
        f = ReadLineAndGetVector(fbuffer);
        try
        {
            if (f.size() < 1)
            {
                sendErrorMessage(message, ERR_CODE_NO_ARGUMENTS);
                sendCodeMessage(message, MSG_FAILED);
                return MSG_FAILED;
            }
            if (f[0] == "help")
            {
                std::system("cls");
                perfect_print("---------IN MENU----", 5);
                perfect_print("\thelp - get help", 5);
                perfect_print("\tstart - start game", 5);
                perfect_print("\tc_d [1/2/3/4] - change difficulty (EXAMPLE: \"c_d 2\")", 5);
                perfect_print("\t\t1 - EASY 10x10", 5);
                perfect_print("\t\t2 - NORMAL 32x32", 5);
                perfect_print("\t\t3 - HARD 64x64", 5);
                perfect_print("\t\t4 - CUSTOM (EXAMPLE: \"c_d 4 100 100 40\" ; \"c_d 4 100 100 20%\")", 5);
                perfect_print("\texit - stop game", 5);
                perfect_print("---------IN GAME----", 5);
                perfect_print("\tflag [x] [y] - place or take a flag on any place", 5);
                perfect_print("\topen [x] [y] - open a cell", 5);
                perfect_print("Ok? (write anything) >>>", 5, ' ');
                std::cin.get();
                std::system("cls");
            }
            else if (f[0] == "start")
            {
                sendMessage(message, GM_STARTED_MSG); //!!!!!!!!!!!!!!!!!!
                sendCodeMessage(message, MSG_GOOD);
            }
            else if (f[0] == "exit")
            {
                sendCodeMessage(message, MSG_END);
            }
            else if (f[0] == "c_d")
            {
                if (f.size() >= 2)
                {
                    if (f[1] == "1")
                    {
                        difficulty = DF_EASY;
                    }
                    else if (f[1] == "2")
                    {
                        difficulty = DF_NORMAL;
                    }
                    else if (f[1] == "3")
                    {
                        difficulty = DF_HARD;
                    }
                    else if (f[1] == "4")
                    {
                        if (f.size() < 5)
                        {
                            sendErrorMessage(message, ERR_CODE_INVALID_ARGUMENT);
                            sendCodeMessage(message, MSG_FAILED);
                            return MSG_FAILED;
                        }
                        else
                        {
                            try
                            {
                                width = std::stoi(f[2]);
                                height = std::stoi(f[3]);
                                if (f[4].at(f[4].size() - 1) == '%')
                                {
                                    bomb_Percent = true;
                                    f[4].pop_back();
                                    count_of_bombs = std::stoi(f[4]);
                                    difficulty = DF_CUSTOM;
                                    return MSG_GOOD;
                                }
                                else
                                {
                                    bomb_Percent = false;
                                    count_of_bombs = std::stoi(f[4]);
                                    difficulty = DF_CUSTOM;
                                    return MSG_GOOD;
                                }
                                difficulty = DF_CUSTOM;
                            }
                            catch (const std::exception& ex)
                            {
                                sendErrorMessage(message, ERR_CODE_EXCEPTION);
                                message->ch_ex[0] = (char*)ex.what();
                                sendCodeMessage(message, MSG_FAILED);
                                return MSG_FAILED;
                            }

                        }
                    }
                    else
                    {
                        sendErrorMessage(message, ERR_CODE_INVALID_ARGUMENT);
                        sendCodeMessage(message, MSG_FAILED);
                        return MSG_FAILED;
                    }
                }
                else
                {
                    sendErrorMessage(message, ERR_CODE_NO_ARGUMENTS);
                    sendCodeMessage(message, MSG_FAILED);
                    return MSG_FAILED;
                }
            }
            else if (f[0] == "exit")
            {
                return MSG_END;
            }
        }
        catch (const std::exception& ex)
        {
            sendErrorMessage(message, ERR_CODE_EXCEPTION);
            message->ch_ex[0] = (char*)ex.what();
            sendCodeMessage(message, MSG_FAILED);
            return MSG_FAILED;
        }

        return MSG_GOOD;
    default:
        return MSG_GOOD;
    }
    return 0;
}



//
int main(int argc, char* argv[])
{

    msg = newMSG();
    std::map<XY, cell*>* x = new std::map<XY, cell*>;

    sendMessage(msg, GM_INMENU_MSG);
    while (CheckMsg(msg))
    {
        GameProc(msg, *x);
    }

    if (!(msg->error_code == 0 || !(msg->error_code)))
    {
        sendMessage(msg, GM_DELETE_MSG);
        GameProc(msg, *x);
        showError(msg);
    }
    delete x;
    delete msg;
    x = nullptr;
    msg = nullptr;
    return 0;
}