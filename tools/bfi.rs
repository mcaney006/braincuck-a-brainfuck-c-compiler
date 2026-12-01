// Minimal Brainfuck interpreter used to run and test cc.bf.
// 8-bit wrapping cells. EOF behaviour selectable: 0 (default), 255, or unchanged.
// With -d, "{N}" in the source asserts that the data pointer equals N (a comment
// to any normal interpreter), which is how the hand-written source is checked.
use std::io::{Read, Write};

fn main() {
    let args: Vec<String> = std::env::args().collect();
    let mut debug = false;
    let mut eof: i32 = 0; // 0 => store 0, 255 => store 255, -1 => leave cell unchanged
    let mut path = None;
    for a in &args[1..] {
        match a.as_str() {
            "-d" => debug = true,
            "--eof=0" => eof = 0,
            "--eof=255" => eof = 255,
            "--eof=keep" => eof = -1,
            _ => path = Some(a.clone()),
        }
    }
    let path = path.expect("usage: bfi [-d] [--eof=0|255|keep] prog.bf < input");
    let src = std::fs::read(&path).expect("cannot read program");
    // Compile to ops: (kind, arg, line)
    let mut ops: Vec<(u8, usize, usize)> = Vec::new();
    let mut stack = Vec::new();
    let mut line = 1usize;
    let mut i = 0usize;
    while i < src.len() {
        let c = src[i];
        match c {
            b'\n' => line += 1,
            b'+' | b'-' | b'<' | b'>' | b'.' | b',' => ops.push((c, 0, line)),
            b'[' => { stack.push(ops.len()); ops.push((c, 0, line)); }
            b']' => {
                let j = stack.pop().unwrap_or_else(|| panic!("unmatched ] at line {}", line));
                ops[j].1 = ops.len();
                ops.push((c, j, line));
            }
            b'{' if debug => {
                let mut j = i + 1; let mut n = 0usize;
                while j < src.len() && src[j].is_ascii_digit() { n = n * 10 + (src[j] - b'0') as usize; j += 1; }
                if j < src.len() && src[j] == b'}' && j > i + 1 { ops.push((b'{', n, line)); i = j; }
            }
            _ => {}
        }
        i += 1;
    }
    if let Some(j) = stack.pop() { panic!("unmatched [ at line {}", ops[j].2); }
    let mut input = Vec::new();
    std::io::stdin().read_to_end(&mut input).unwrap();
    let mut inp = 0usize;
    let mut tape = vec![0u8; 1 << 20];
    let mut p = 0usize;
    let mut pc = 0usize;
    let mut out: Vec<u8> = Vec::new();
    let mut steps: u64 = 0;
    let limit: u64 = 200_000_000_000;
    while pc < ops.len() {
        let (k, a, ln) = ops[pc];
        match k {
            b'+' => tape[p] = tape[p].wrapping_add(1),
            b'-' => tape[p] = tape[p].wrapping_sub(1),
            b'>' => { p += 1; if p >= tape.len() { fail(&out, &format!("pointer ran off the right end (line {})", ln)); } }
            b'<' => { if p == 0 { fail(&out, &format!("pointer ran off the left end (line {})", ln)); } p -= 1; }
            b'.' => out.push(tape[p]),
            b',' => {
                if inp < input.len() { tape[p] = input[inp]; inp += 1; }
                else if eof >= 0 { tape[p] = eof as u8; }
            }
            b'[' => if tape[p] == 0 { pc = a; },
            b']' => if tape[p] != 0 { pc = a; },
            b'{' => if p != a { fail(&out, &format!("assertion failed at line {}: pointer is {}, expected {}", ln, p, a)); },
            _ => {}
        }
        pc += 1;
        steps += 1;
        if steps > limit { fail(&out, &format!("step limit exceeded near line {} (pointer {})", ln, p)); }
    }
    std::io::stdout().write_all(&out).unwrap();
}

fn fail(out: &[u8], msg: &str) -> ! {
    std::io::stdout().write_all(out).unwrap();
    eprintln!("bfi: {}", msg);
    std::process::exit(2);
}
