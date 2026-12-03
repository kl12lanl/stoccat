#[derive(Clone, Copy, Default)]
struct Move { from: usize, to: usize }

const INIT_BOARD: [char; 64] = [
    'r','n','b','q','k','b','n','r',
    'p','p','p','p','p','p','p','p',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    'P','P','P','P','P','P','P','P',
    'R','N','B','Q','K','B','N','R',
];

fn piece_value(p: char) -> i32 {
    match p {
        'P' => 100, 'N' => 320, 'B' => 330, 'R' => 500, 'Q' => 900, 'K' => 20000,
        'p' => -100, 'n' => -320, 'b' => -330, 'r' => -500, 'q' => -900, 'k' => -20000,
        _ => 0,
    }
}

fn evaluate(b: &[char; 64]) -> i32 {
    b.iter().map(|&p| piece_value(p)).sum()
}

fn generate_moves(b: &[char; 64], is_white: bool) -> Vec<Move> {
    let mut moves = Vec::new();
    let dirs_n = [(-2,-1),(-2,1),(-1,-2),(-1,2),(1,-2),(1,2),(2,-1),(2,1)];
    let dirs_b = [(-1,-1),(-1,1),(1,-1),(1,1)];
    let dirs_r = [(-1,0),(1,0),(0,-1),(0,1)];
    let dirs_qk = [(-1,-1),(-1,1),(1,-1),(1,1),(-1,0),(1,0),(0,-1),(0,1)];

    for (idx, &p) in b.iter().enumerate() {
        if p == '.' || p.is_uppercase() != is_white { continue; }
        let (r, c) = ((idx / 8) as isize, (idx % 8) as isize);
        let pt = p.to_ascii_uppercase();

        if pt == 'P' {
            let (step, start_row) = if is_white { (-1, 6) } else { (1, 1) };
            let nr = r + step;
            if (0..8).contains(&nr) {
                let to = (nr * 8 + c) as usize;
                if b[to] == '.' {
                    moves.push(Move { from: idx, to });
                    let nr2 = r + 2 * step;
                    let to2 = (nr2 * 8 + c) as usize;
                    if r == start_row && b[to2] == '.' {
                        moves.push(Move { from: idx, to: to2 });
                    }
                }
                for dc in [-1, 1] {
                    let nc = c + dc;
                    if (0..8).contains(&nc) {
                        let cap = (nr * 8 + nc) as usize;
                        if b[cap] != '.' && b[cap].is_uppercase() != is_white {
                            moves.push(Move { from: idx, to: cap });
                        }
                    }
                }
            }
        } else {
            let (dirs, slide): (&[(isize, isize)], bool) = match pt {
                'N' => (&dirs_n, false),
                'B' => (&dirs_b, true),
                'R' => (&dirs_r, true),
                'Q' => (&dirs_qk, true),
                _   => (&dirs_qk, false),
            };
            for &(dr, dc) in dirs {
                let (mut nr, mut nc) = (r + dr, c + dc);
                while (0..8).contains(&nr) && (0..8).contains(&nc) {
                    let to = (nr * 8 + nc) as usize;
                    if b[to] == '.' {
                        moves.push(Move { from: idx, to });
                    } else {
                        if b[to].is_uppercase() != is_white {
                            moves.push(Move { from: idx, to });
                        }
                        break;
                    }
                    if !slide { break; }
                    nr += dr; nc += dc;
                }
            }
        }
    }
    moves
}

fn alphabeta(b: [char; 64], depth: u8, mut alpha: i32, mut beta: i32, is_white: bool) -> (i32, Move) {
    if depth == 0 { return (evaluate(&b), Move::default()); }
    let moves = generate_moves(&b, is_white);
    if moves.is_empty() { return (evaluate(&b), Move::default()); }
    let mut best_move = moves[0];

    if is_white {
        let mut max_eval = i32::MIN + 1;
        for m in moves {
            let mut nb = b;
            nb[m.to] = nb[m.from]; nb[m.from] = '.';
            let (ev, _) = alphabeta(nb, depth - 1, alpha, beta, false);
            if ev > max_eval { max_eval = ev; best_move = m; }
            alpha = alpha.max(ev);
            if beta <= alpha { break; }
        }
        (max_eval, best_move)
    } else {
        let mut min_eval = i32::MAX;
        for m in moves {
            let mut nb = b;
            nb[m.to] = nb[m.from]; nb[m.from] = '.';
            let (ev, _) = alphabeta(nb, depth - 1, alpha, beta, true);
            if ev < min_eval { min_eval = ev; best_move = m; }
            beta = beta.min(ev);
            if beta <= alpha { break; }
        }
        (min_eval, best_move)
    }
}

fn alg(idx: usize) -> String {
    format!("{}{}", (b'a' + (idx % 8) as u8) as char, 8 - (idx / 8))
}

fn main() {
    let (score, m) = alphabeta(INIT_BOARD, 3, i32::MIN + 1, i32::MAX, true);
    println!("Rust Best Move: {}{} (Score: {})", alg(m.from), alg(m.to), score);
}
