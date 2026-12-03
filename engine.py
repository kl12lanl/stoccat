import math

BOARD = list(
    "rnbqkbnr"
    "pppppppp"
    "........"
    "........"
    "........"
    "........"
    "PPPPPPPP"
    "RNBQKBNR"
)

VALUES = {'P': 100, 'N': 320, 'B': 330, 'R': 500, 'Q': 900, 'K': 20000,
          'p': -100, 'n': -320, 'b': -330, 'r': -500, 'q': -900, 'k': -20000}

DIRS = {
    'N': [(-2,-1),(-2,1),(-1,-2),(-1,2),(1,-2),(1,2),(2,-1),(2,1)],
    'B': [(-1,-1),(-1,1),(1,-1),(1,1)],
    'R': [(-1,0),(1,0),(0,-1),(0,1)],
    'Q': [(-1,-1),(-1,1),(1,-1),(1,1),(-1,0),(1,0),(0,-1),(0,1)],
    'K': [(-1,-1),(-1,1),(1,-1),(1,1),(-1,0),(1,0),(0,-1),(0,1)]
}

def evaluate(board):
    return sum(VALUES.get(p, 0) for p in board)

def generate_moves(board, is_white):
    moves = []
    for idx, p in enumerate(board):
        if p == '.' or p.isupper() != is_white:
            continue
        r, c = divmod(idx, 8)
        pt = p.upper()
        if pt == 'P':
            step = -1 if is_white else 1
            start_row = 6 if is_white else 1
            if 0 <= r + step < 8 and board[(r + step)*8 + c] == '.':
                moves.append((idx, (r + step)*8 + c))
                if r == start_row and board[(r + 2*step)*8 + c] == '.':
                    moves.append((idx, (r + 2*step)*8 + c))
            for dc in (-1, 1):
                if 0 <= r + step < 8 and 0 <= c + dc < 8:
                    target = board[(r + step)*8 + (c + dc)]
                    if target != '.' and target.isupper() != is_white:
                        moves.append((idx, (r + step)*8 + (c + dc)))
        else:
            slide = pt in ('B', 'R', 'Q')
            for dr, dc in DIRS[pt]:
                nr, nc = r + dr, c + dc
                while 0 <= nr < 8 and 0 <= nc < 8:
                    target = board[nr*8 + nc]
                    if target == '.':
                        moves.append((idx, nr*8 + nc))
                    else:
                        if target.isupper() != is_white:
                            moves.append((idx, nr*8 + nc))
                        break
                    if not slide:
                        break
                    nr += dr
                    nc += dc
    return moves

def alphabeta(board, depth, alpha, beta, is_white):
    if depth == 0:
        return evaluate(board), None
    moves = generate_moves(board, is_white)
    if not moves:
        return evaluate(board), None
    best_move = moves[0]
    if is_white:
        max_eval = -math.inf
        for f, t in moves:
            b_copy = board[:]
            b_copy[t], b_copy[f] = b_copy[f], '.'
            ev, _ = alphabeta(b_copy, depth - 1, alpha, beta, False)
            if ev > max_eval:
                max_eval, best_move = ev, (f, t)
            alpha = max(alpha, ev)
            if beta <= alpha:
                break
        return max_eval, best_move
    else:
        min_eval = math.inf
        for f, t in moves:
            b_copy = board[:]
            b_copy[t], b_copy[f] = b_copy[f], '.'
            ev, _ = alphabeta(b_copy, depth - 1, alpha, beta, True)
            if ev < min_eval:
                min_eval, best_move = ev, (f, t)
            beta = min(beta, ev)
            if beta <= alpha:
                break
        return min_eval, best_move

def idx_to_alg(idx):
    r, c = divmod(idx, 8)
    return f"{chr(ord('a') + c)}{8 - r}"

score, move = alphabeta(BOARD, 3, -math.inf, math.inf, True)
print(f"Python Best Move: {idx_to_alg(move[0])}{idx_to_alg(move[1])} (Score: {score})")
