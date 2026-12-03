package main

import (
	"fmt"
	"math"
	"unicode"
)

type Move struct{ From, To int }

var initialBoard = [64]rune{
	'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r',
	'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p',
	'.', '.', '.', '.', '.', '.', '.', '.',
	'.', '.', '.', '.', '.', '.', '.', '.',
	'.', '.', '.', '.', '.', '.', '.', '.',
	'.', '.', '.', '.', '.', '.', '.', '.',
	'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P',
	'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R',
}

var pieceValues = map[rune]int{
	'P': 100, 'N': 320, 'B': 330, 'R': 500, 'Q': 900, 'K': 20000,
	'p': -100, 'n': -320, 'b': -330, 'r': -500, 'q': -900, 'k': -20000,
}

var dirs = map[rune][][2]int{
	'N': {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}},
	'B': {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}},
	'R': {{-1, 0}, {1, 0}, {0, -1}, {0, 1}},
	'Q': {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}, {-1, 0}, {1, 0}, {0, -1}, {0, 1}},
	'K': {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}, {-1, 0}, {1, 0}, {0, -1}, {0, 1}},
}

func evaluate(b [64]rune) int {
	score := 0
	for _, p := range b {
		score += pieceValues[p]
	}
	return score
}

func generateMoves(b [64]rune, isWhite bool) []Move {
	var moves []Move
	for idx, p := range b {
		if p == '.' || unicode.IsUpper(p) != isWhite {
			continue
		}
		r, c := idx/8, idx%8
		pt := unicode.ToUpper(p)
		if pt == 'P' {
			step, startRow := 1, 1
			if isWhite {
				step, startRow = -1, 6
			}
			if r+step >= 0 && r+step < 8 && b[(r+step)*8+c] == '.' {
				moves = append(moves, Move{idx, (r+step)*8 + c})
				if r == startRow && b[(r+2*step)*8+c] == '.' {
					moves = append(moves, Move{idx, (r+2*step)*8 + c})
				}
			}
			for _, dc := range []int{-1, 1} {
				if r+step >= 0 && r+step < 8 && c+dc >= 0 && c+dc < 8 {
					t := b[(r+step)*8+(c+dc)]
					if t != '.' && unicode.IsUpper(t) != isWhite {
						moves = append(moves, Move{idx, (r+step)*8 + (c + dc)})
					}
				}
			}
		} else {
			slide := pt == 'B' || pt == 'R' || pt == 'Q'
			for _, d := range dirs[pt] {
				nr, nc := r+d[0], c+d[1]
				for nr >= 0 && nr < 8 && nc >= 0 && nc < 8 {
					t := b[nr*8+nc]
					if t == '.' {
						moves = append(moves, Move{idx, nr*8 + nc})
					} else {
						if unicode.IsUpper(t) != isWhite {
							moves = append(moves, Move{idx, nr*8 + nc})
						}
						break
					}
					if !slide {
						break
					}
					nr += d[0]
					nc += d[1]
				}
			}
		}
	}
	return moves
}

func alphabeta(b [64]rune, depth, alpha, beta int, isWhite bool) (int, Move) {
	if depth == 0 {
		return evaluate(b), Move{}
	}
	moves := generateMoves(b, isWhite)
	if len(moves) == 0 {
		return evaluate(b), Move{}
	}
	bestMove := moves[0]
	if isWhite {
		maxEval := math.MinInt32
		for _, m := range moves {
			nb := b
			nb[m.To], nb[m.From] = nb[m.From], '.'
			ev, _ := alphabeta(nb, depth-1, alpha, beta, false)
			if ev > maxEval {
				maxEval, bestMove = ev, m
			}
			if ev > alpha {
				alpha = ev
			}
			if beta <= alpha {
				break
			}
		}
		return maxEval, bestMove
	} else {
		minEval := math.MaxInt32
		for _, m := range moves {
			nb := b
			nb[m.To], nb[m.From] = nb[m.From], '.'
			ev, _ := alphabeta(nb, depth-1, alpha, beta, true)
			if ev < minEval {
				minEval, bestMove = ev, m
			}
			if ev < beta {
				beta = ev
			}
			if beta <= alpha {
				break
			}
		}
		return minEval, bestMove
	}
}

func alg(idx int) string {
	return fmt.Sprintf("%c%d", 'a'+(idx%8), 8-(idx/8))
}

func main() {
	score, move := alphabeta(initialBoard, 3, math.MinInt32, math.MaxInt32, true)
	fmt.Printf("Go Best Move: %s%s (Score: %d)\n", alg(move.From), alg(move.To), score)
