// rustc 03.rs
// ./03

use std::fs::File;
use std::io::{self, Read};

fn main() -> io::Result<()> {
    let mut file = File::open("../input")?;
    let mut data = String::new();

    file.read_to_string(&mut data)?;
    // https://users.rust-lang.org/t/how-to-faster-remove-line-breaks-and-spaces/65838/2
    data.retain(|c| !c.is_whitespace());
    let nchar_tot: usize = data.chars().count();
    let nchar_row: usize = (nchar_tot as f64).sqrt() as usize;
    
    // println!("{data}");
    // println!("{nchar_tot} {nchar_row}");

    // Convert data to a Vector so we can more efficiently iterate
    // through it
    let data_v: Vec<char> = data.chars().collect();

    let mut i: usize;
    let mut j: usize;
    let mut k: usize;
    let mut c: char;
    let mut ii: usize;
    let mut jj: usize;
    let mut kl: usize;
    let mut kr: usize;
    let mut dx: usize;
    let mut cc: char;
    let mut ns: usize;

    i = 0;
    ns = 0;
    while i < nchar_row {
        j = 0;
        while j < nchar_row {
            // println!("{i} {j}");
            k = nchar_row * i + j;
            c = data_v[k];  // data.chars().nth(k).expect("message");
            // println!("{c}");

            // Stop whenever we meet a #
            if c == '#' {
                jj = j+1;
                while jj < nchar_row {
                    k = nchar_row * i + jj;
                    cc = data_v[k];
                    if cc == '#' {
                        // Now check to see if there is a # on the
                        // corresponding row
                        dx = jj - j;
                        ii = i + dx;
                        
                        kl = nchar_row * ii + j;
                        kr = nchar_row * ii + jj;

                        
                        if (kl < nchar_tot) && (kr < nchar_tot) {
                            if (data_v[nchar_row * ii + j] == '#') && (data_v[nchar_row * ii + jj] == '#') {
                            ns += 1;
                            }
                        }
                    }
                    jj += 1;
                }
                
            }

            // scan across the columns until we meet another #
            // scan down the rows until we meet another #, and check there is another in the same column as the right-hand #
            // +1 to the number of squares

            // n.b. these are *squares*, so we should keep track of
            // how many columns between the # -- then we just need to
            // scan down that many rows

            j += 1;
        }
        i += 1;
    }

    println!("{ns}");
    
    Ok(())
}
