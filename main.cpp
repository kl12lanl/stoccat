#include <iostream>
#include <vector>
#include <array>
#include <cctype>
#include <algorithm>
#include <string>

struct Move { int from, to; };
using Board = std::array<char, 64>;

const Board INIT_BOARD = {
    'r','n','b','q','k','b','n','r',
    'p','p','p','p','p','p','p','p',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    'P','P','P','P','P','P','P','P',
    'R','N','B','Q','K','B','N','R'
};

int pieceValue(char p) {
    switch (p) {
        case 'P': return 100;  case 'N': return 320;  case 'B': return 330;
        case 'R': return 500;  case 'Q': return 900;  case 'K': return 20000;
        case 'p': return -100; case 'n': return -320; case 'b': return -330;
        case 'r': return -500; case 'q': return -900; case 'k': return -20000;
        default: return 0;
    }
}

int evaluate(const Board& b) {
    int score = 0;
    for (char p : b) score += pieceValue(p);
    return score;
}

std::vector<Move> generateMoves(const Board& b, bool isWhite) {
    std::vector<Move> moves;
    const int dN[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
    const int dB[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    const int dR[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    const int dQ[8][2] = {{-1,-1},{-1,1},{1,-1},{1,1},{-1,0},{1,0},{0,-1},{0,1}};

    for (int idx = 0; idx < 64; ++idx) {
        char p = b[idx];
        if (p == '.' || (bool)std::isupper(p) != isWhite) continue;
        int r = idx / 8, c = idx % 8;
        char pt = std::toupper(p);

        if (pt == 'P') {
            int step = isWhite ? -1 : 1;
            int startRow = isWhite ? 6 : 1;
            if (r + step >= 0 && r + step < 8) {
                int to = (r + step) * 8 + c;
                if (b[to] == '.') {
                    moves.push_back({idx, to});
                    int to2 = (r + 2 * step) * 8 + c;
                    if (r == startRow && b[to2] == '.') moves.push_back({idx, to2});
                }
                for (int dc : {-1, 1}) {
                    if (c + dc >= 0 && c + dc < 8) {
                        int cap = (r + step) * 8 + (c + dc);
                        if (b[cap] != '.' && (bool)std::isupper(b[cap]) != isWhite)
                            moves.push_back({idx, cap});
                    }
                }
            }
        } else {
            const int (*dirs)[2] = (pt == 'N') ? dN : (pt == 'B') ? dB : (pt == 'R') ? dR : dQ;
            int count = (pt == 'B' || pt == 'R') ? 4 : 8;
            bool slide = (pt == 'B' || pt == 'R' || pt == 'Q');

            for (int i = 0; i < count; ++i) {
                int nr = r + dirs[i][0], nc = c + dirs[i][1];
                while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                    int to = nr * 8 + nc;
                    if (b[to] == '.') {
                        moves.push_back({idx, to});
                    } else {
                        if ((bool)std::isupper(b[to]) != isWhite) moves.push_back({idx, to});
                        break;
                    }
                    if (!slide) break;
                    nr += dirs[i][0]; nc += dirs[i][1];
                }
            }
        }
    }
    return moves;
}

std::pair<int, Move> alphabeta(Board b, int depth, int alpha, int beta, bool isWhite) {
    if (depth == 0) return {evaluate(b), {0, 0}};
    auto moves = generateMoves(b, isWhite);
    if (moves.empty()) return {evaluate(b), {0, 0}};
    Move bestMove = moves[0];

    if (isWhite) {
        int maxEval = -1000000;
        for (auto m : moves) {
            Board nb = b;
            nb[m.to] = nb[m.from]; nb[m.from] = '.';
            int ev = alphabeta(nb, depth - 1, alpha, beta, false).first;
            if (ev > maxEval) { maxEval = ev; bestMove = m; }
            alpha = std::max(alpha, ev);
            if (beta <= alpha) break;
        }
        return {maxEval, bestMove};
    } else {
        int minEval = 1000000;
        for (auto m : moves) {
            Board nb = b;
            nb[m.to] = nb[m.from]; nb[m.from] = '.';
            int ev = alphabeta(nb, depth - 1, alpha, beta, true).first;
            if (ev < minEval) { minEval = ev; bestMove = m; }
            beta = std::min(beta, ev);
            if (beta <= alpha) break;
        }
        return {minEval, bestMove};
    }
}

std::string alg(int idx) {
    return std::string(1, 'a' + (idx % 8)) + std::to_string(8 - (idx / 8));
}

int main() {
    auto res = alphabeta(INIT_BOARD, 3, -1000000, 1000000, true);
    std::cout << "C++ Best Move: " << alg(res.second.from) << alg(res.second.to)
              << " (Score: " << res.first << ")\n";
    return 0;
}
