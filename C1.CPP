// 根据checklist修改后的C1
// 待修改为C2
#include <iostream>
#include <stdio.h>
#include <string>

#include <iostream>
#include <string>
#include <sstream>

// 根据issue #1修改
// 修改点1: 使用更简洁的胜利条件检查
bool isWin(char game[3][3]) {
    // 检查所有行
    for (int i = 0; i < 3; i++) {
        if (game[i][0] != ' ' && game[i][0] == game[i][1] && game[i][1] == game[i][2]) {
            return true;
        }
    }
    
    // 检查所有列
    for (int j = 0; j < 3; j++) {
        if (game[0][j] != ' ' && game[0][j] == game[1][j] && game[1][j] == game[2][j]) {
            return true;
        }
    }
    
    // 检查对角线
    if (game[0][0] != ' ' && game[0][0] == game[1][1] && game[1][1] == game[2][2]) {
        return true;
    }
    if (game[0][2] != ' ' && game[0][2] == game[1][1] && game[1][1] == game[2][0]) {
        return true;
    }
    
    return false;
}

int main() {
    char game[3][3] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}}; // 明确初始化每个元素
    bool turn = false; // false表示玩家1的回合，true表示玩家2的回合
    int moves = 0; // 跟踪有效移动次数
    
    std::cout << "X = Player 1" << std::endl << "O = Player 2" << std::endl;
    
    while (moves < 9) {
        // 显示当前玩家
        if (!turn) {
            std::cout << "Player 1: ";
        } else {
            std::cout << "Player 2: ";
        }
        
        std::cout << "Which cell to mark? i:[1..3], j:[1..3]: ";
        
        std::string input;
        std::getline(std::cin, input);
        
        // 修改点2: 更健壮的输入解析
        std::stringstream ss(input);
        char comma;
        int i, j;
        
        // 尝试两种格式: "i j" 或 "i,j"
        if (!(ss >> i)) {
            std::cout << "Invalid input! Please enter two numbers." << std::endl;
            continue;
        }
        
        if (ss >> comma) {
            if (comma == ',') {
                if (!(ss >> j)) {
                    std::cout << "Invalid input! Please enter two numbers." << std::endl;
                    continue;
                }
            } else {
                // 如果不是逗号，尝试将comma转换回数字
                ss.putback(comma);
                if (!(ss >> j)) {
                    std::cout << "Invalid input! Please enter two numbers." << std::endl;
                    continue;
                }
            }
        } else {
            // 如果没有逗号，尝试读取第二个数字
            if (!(ss >> j)) {
                std::cout << "Invalid input! Please enter two numbers." << std::endl;
                continue;
            }
        }
        
        // 修改点3: 在调整索引前检查范围，防止数组越界
        if (i < 1 || i > 3 || j < 1 || j > 3) {
            std::cout << "Input out of bounds! Please enter values between 1 and 3." << std::endl;
            continue;
        }
        
        // 调整索引为0-based
        i--;
        j--;
        
        // 修改点4: 检查位置是否已被占用
        if (game[i][j] != ' ') {
            std::cout << "This cell is already occupied! Please choose another." << std::endl;
            continue;
        }
        
        // 放置标记
        if (!turn) {
            game[i][j] = 'X';
        } else {
            game[i][j] = 'O';
        }
        
        moves++; // 增加有效移动计数
        
        // 显示当前游戏板
        std::cout << "Current board:" << std::endl;
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                std::cout << game[row][col];
                if (col < 2) std::cout << "|";
            }
            std::cout << std::endl;
            if (row < 2) std::cout << "-+-+-" << std::endl;
        }
        
        // 检查胜利条件
        if (isWin(game)) {
            if (!turn) {
                std::cout << "Player 1 wins!" << std::endl;
            } else {
                std::cout << "Player 2 wins!" << std::endl;
            }
            break;
        }
        
        // 切换玩家
        turn = !turn;
    }
    
    // 修改点5: 正确判断平局条件
    if (moves == 9 && !isWin(game)) {
        std::cout << "It's a tie!" << std::endl;
    }
    
    return 0;
}
