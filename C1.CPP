// 根据checklist修改后的C1
// 待修改
#include <iostream>
#include <stdio.h>
#include <string>

bool isWin(char game[3][3]) {
    bool win = false;
    if (game[0][0] == game[0][1] && game[0][1] == game[0][2] && (game[0][0] == 'X' || game[0][0] == 'O')) win = true;
    if (game[1][0] == game[1][1] && game[1][1] == game[1][2] && (game[1][0] == 'X' || game[1][0] == 'O')) win = true;
    if (game[2][0] == game[2][1] && game[2][1] == game[2][2] && (game[2][0] == 'X' || game[2][0] == 'O')) win = true;
    // column
    if (game[0][0] == game[1][0] && game[1][0] == game[2][0] && (game[0][0] == 'X' || game[0][0] == 'O')) win = true;
    if (game[0][1] == game[1][1] && game[1][1] == game[2][1] && (game[0][1] == 'X' || game[0][1] == 'O')) win = true;
    if (game[0][2] == game[1][2] && game[1][2] == game[2][2] && (game[0][2] == 'X' || game[0][2] == 'O')) win = true;
    // diagonal
    if (game[0][0] == game[1][1] && game[1][1] == game[2][2] && (game[0][0] == 'X' || game[0][0] == 'O')) win = true;
    if (game[0][2] == game[1][1] && game[1][1] == game[2][0] && (game[0][2] == 'X' || game[0][2] == 'O')) win = true;
    return win;
}

int main() {
    int i, j;
    char game[3][3] = { ' ' }; // Tic-tac-toe
    char player1 = 'X';
    char player2 = 'O';
    bool turn = true; // false for player 1's turn, true for player 2's turn. Player 1 first.
    std::cout << "X = Player 1" << std::endl << "O = Player 2" << std::endl;
    
    // 修改点1: 将n的定义移到循环外部，以便后续判断平局
    int n;
    for (n = 0; n < 9; n++) {
        turn = !turn;
        if (turn == false)
            std::cout << "Player 1: ";
        else
            std::cout << "Player 2: ";
        std::cout << "Which cell to mark? i:[1..3], j:[1..3]: ";
        
        // 修改点2: 处理输入验证和格式问题
        std::string input;
        std::getline(std::cin, input);
        
        // 清除输入中的逗号和其他非数字字符
        size_t pos = input.find(',');
        if (pos != std::string::npos) {
            input.replace(pos, 1, " ");
        }
        
        // 使用sscanf安全地解析输入
        if (sscanf_s(input.c_str(), "%d %d", &i, &j) != 2) {
            std::cout << "Invalid input! Please enter two numbers separated by space or comma." << std::endl;
            n--; // 不计数此次无效输入
            continue;
        }
        
        // 修改点3: 调整索引从1-based到0-based
        i--; j--;
        
        // 修改点4: 验证输入范围
        if (i < 0 || i > 2 || j < 0 || j > 2) {
            std::cout << "Input out of bounds! Please enter values between 1 and 3." << std::endl;
            n--; // 不计数此次无效输入
            continue;
        }
        
        // 修改点5: 检查位置是否已被占用
        if (game[i][j] != ' ') {
            std::cout << "This cell is already occupied! Please choose another." << std::endl;
            n--; // 不计数此次无效输入
            continue;
        }
        
        if (turn == false)
            game[i][j] = 'X';
        else
            game[i][j] = 'O';
        
        if (isWin(game)) {
            std::cout << "Win!" << std::endl;
            break;
        }
    }
    
    // 修改点6: 正确判断平局条件（当所有格子填满且没有赢家时）
    if (n == 9 && !isWin(game)) {
        std::cout << "Tie!" << std::endl;
    }
    
    // 显示游戏板
    std::cout << game[0][0] << " " << game[0][1] << " " << game[0][2] << std::endl;
    std::cout << game[1][0] << " " << game[1][1] << " " << game[1][2] << std::endl;
    std::cout << game[2][0] << " " << game[2][1] << " " << game[2][2] << std::endl;
    
    return 0;
}
