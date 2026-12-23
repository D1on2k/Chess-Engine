#include <iostream>
#include <stdio.h>

#define U64 unsigned long long 

// b squares
enum {
    a8, b8, c8, d8, e8, f8, g8, h8,
    a7, b7, c7, d7, e7, f7, g7, h7,
    a6, b6, c6, d6, e6, f6, g6, h6,
    a5, b5, c5, d5, e5, f5, g5, h5,
    a4, b4, c4, d4, e4, f4, g4, h4,
    a3, b3, c3, d3, e3, f3, g3, h3,
    a2, b2, c2, d2, e2, f2, g2, h2,
    a1, b1, c1, d1, e1, f1, g1, h1
};

enum {white, black}; // white 0 black 1

const char * square2Coords[] = {
    "a8", "b8", "c8", "d8", "e8", "f8", "g8", "h8",
    "a7", "b7", "c7", "d7", "e7", "f7", "g7", "h7",
    "a6", "b6", "c6", "d6", "e6", "f6", "g6", "h6",
    "a5", "b5", "c5", "d5", "e5", "f5", "g5", "h5",
    "a4", "b4", "c4", "d4", "e4", "f4", "g4", "h4",
    "a3", "b3", "c3", "d3", "e3", "f3", "g3", "h3",
    "a2", "b2", "c2", "d2", "e2", "f2", "g2", "h2",
    "a1", "b1", "c1", "d1", "e1", "f1", "g1", "h1"
};

#define set_bit(bitboard, square) (bitboard |= (1ULL << square))
#define get_bit(bitboard, square) (bitboard &  (1ULL << square))
#define pop_bit(bitboard, square) (get_bit(bitboard, square) ? bitboard ^= (1ULL << square) : 0)

// count bits in the bitboard
#define count_bits(bitboard) __builtin_popcountll(bitboard)
#define get_lsb_index(bitboard) __builtin_ctzll(bitboard) // least significant 1st bit index so i dont forget

/* could use the kernighan algorithm but the compilers function offers compiler optimization and is way faster for my case
static inline int bit_count(U64 bitboard) {
    int count = 0;

    while (bitboard) {
        count++;

        bitboard &= bitboard - 1;
    }

    return count;
}
*/



void print_bitboards(U64 bitboard) {
    std::cout << std::endl;

    for (int rank = 0; rank < 8; rank++) {
        // loop over board files
        for (int file = 0; file < 8; file++) {
            // conve file and rank to index
            int square = rank * 8 + file;

            if (!file) {
                printf("  %d ", 8 - rank);
            }
            
            printf(" %d", get_bit(bitboard, square) ? 1:0);
        }

        std::cout << std::endl;
    }
    printf("\n     a b c d e f g h\n\n"); // print board files

    printf("    Bitboard: %llud\n\n", bitboard); // print bitboard as u decimanl num
}

const U64 notAFile = 18374403900871474942ULL;
//const U64 notAFile = 18446744073709551615ULL;

const U64 notBFile = 9187201950435737471ULL;

const U64 notCFile = 4557430888798830399ULL;

const U64 notDFile = 18229723555195321596ULL;

// pawn attack table array 1 side array 2 square
U64 pawn_attack[2][64];

U64 knight_attack[64];

U64 king_attack[64];

// gen pawn attack
U64 mask_panwn_attack(int side, int square) {
    U64 attacks = 0ULL;

    // piece bitboard
    U64 bitboard = 0ULL; // 0 unsigned long long

    // set piece on board
    set_bit(bitboard, square);

    // white pawns

    if (!side) {
        if ((bitboard >> 7) & notAFile) attacks |= (bitboard >> 7);
        if ((bitboard >> 9) & notBFile) attacks |= (bitboard >> 9);
    }

    else {
        if ((bitboard << 7) & notBFile) attacks |= (bitboard << 7);
        if ((bitboard << 9) & notAFile) attacks |= (bitboard << 9);
    }

    return attacks;
};

U64 mask_knight_attack(int square) {
    U64 attacks = 0ULL;

    // piece bitboard
    U64 bitboard = 0ULL; // 0 unsigned long long

    // set piece on board
    set_bit(bitboard, square);

    // test 17 15 10 6 b
    if ((bitboard >> 17) & notBFile) attacks |= (bitboard >> 17);
    if ((bitboard >> 15) & notAFile) attacks |= (bitboard >> 15);
    if ((bitboard >> 10) & notCFile) attacks |= (bitboard >> 10);
    if ((bitboard >> 6 ) & notDFile) attacks |= (bitboard >> 6 );

    if ((bitboard << 17) & notAFile) attacks |= (bitboard << 17);
    if ((bitboard << 15) & notBFile) attacks |= (bitboard << 15);
    if ((bitboard << 10) & notDFile) attacks |= (bitboard << 10);
    if ((bitboard << 6 ) & notCFile) attacks |= (bitboard << 6 );

    return attacks;
}

U64 mask_king_attack(int square) {
    U64 attacks = 0ULL;

    // piece bitboard
    U64 bitboard = 0ULL; // 0 unsigned long long

    // set piece on board
    set_bit(bitboard, square);

    if (bitboard >> 8) attacks |= (bitboard >> 8);
    if ((bitboard >> 9) & notBFile) attacks |= (bitboard >> 9); // do 7 next
    if ((bitboard >> 7) & notAFile) attacks |= (bitboard >> 7);
    if ((bitboard >> 1) & notBFile) attacks |= (bitboard >> 1);

    if (bitboard << 8) attacks |= (bitboard << 8);
    if ((bitboard << 9) & notAFile) attacks |= (bitboard << 9); // do 7 next
    if ((bitboard << 7) & notBFile) attacks |= (bitboard << 7);
    if ((bitboard << 1) & notAFile) attacks |= (bitboard << 1);

    return attacks;
}

U64 mask_bishop_attack(int square) {
    U64 attacks = 0ULL;

    // init files and ranks
    int r, f;

    // init target rank and file
    int trgt = square / 8;
    int trgf = square % 8;

    for (r = trgt + 1, f = trgf + 1; r <= 6 && f <= 6; r++, f++) {
        attacks |= (1ULL << (r * 8 + f));
    }
    
    for (r = trgt - 1, f = trgf + 1; r >= 1 && f <= 6; r--, f++) {
        attacks |= (1ULL << (r * 8 + f));
    }

    for (r = trgt + 1, f = trgf - 1; r <= 6 && f >= 1; r++, f--) {
        attacks |= (1ULL << (r * 8 + f));
    }
    
    for (r = trgt - 1, f = trgf - 1; r >= 1 && f >= 1; r--, f--) {
        attacks |= (1ULL << (r * 8 + f));
    }

    
    return attacks;
}

// gen bishpo attacsk on the fly
U64 bishop_attack_fly(int square, U64 block) {
    U64 attacks = 0ULL;

    // init files and ranks
    int r, f;

    // init target rank and file
    int trgt = square / 8;
    int trgf = square % 8;

    for (r = trgt + 1, f = trgf + 1; r <= 7 && f <= 7; r++, f++) {
        attacks |= (1ULL << (r * 8 + f));

        if ((1ULL << (r * 8 + f)) & block) 
            break;
    }
    
    for (r = trgt - 1, f = trgf + 1; r >= 1 && f <= 7; r--, f++) {
        attacks |= (1ULL << (r * 8 + f));

        if ((1ULL << (r * 8 + f)) & block) 
            break;
    }

    for (r = trgt + 1, f = trgf - 1; r <= 7 && f >= 0; r++, f--) {
        attacks |= (1ULL << (r * 8 + f));
        
        if ((1ULL << (r * 8 + f)) & block) 
            break;
    }
    
    for (r = trgt - 1, f = trgf - 1; r >= 0 && f >= 0; r--, f--) {
        attacks |= (1ULL << (r * 8 + f));
        
        if ((1ULL << (r * 8 + f)) & block) 
            break;
    }

    
    return attacks;
}

U64 mask_rook_attack(int square) {
    U64 attacks = 0ULL;

    // init files and ranks
    int r, f;

    // init target rank and file
    int trgt = square / 8;
    int trgf = square % 8;

    for (r = trgt + 1; r <= 6; r++) {
        attacks |= (1ULL << (r * 8 + trgf));
    }
    
    for (r = trgt - 1; r >= 1; r--) {
        attacks |= (1ULL << (r * 8 + trgf));
    }
    
    for (f = trgf + 1; f <= 6; f++) {
        attacks |= (1ULL << (trgt * 8 + f));
    }
    
    for (f = trgf - 1; f >= 1; f--) {
        attacks |= (1ULL << (trgt * 8 + f));
    }

    return attacks;
}

U64 rook_attack_fly(int square, U64 block) {
    U64 attacks = 0ULL;

    // init files and ranks
    int r, f;

    // init target rank and file
    int trgt = square / 8;
    int trgf = square % 8;

    for (r = trgt + 1; r <= 7; r++) {
        attacks |= (1ULL << (r * 8 + trgf));
        
        if ((1ULL << (r * 8 + trgf)) & block)
            break;
    }
    
    for (r = trgt - 1; r >= 0; r--) {
        attacks |= (1ULL << (r * 8 + trgf));

        if ((1ULL << (r * 8 + trgf)) & block)
            break;
    }
    
    for (f = trgf + 1; f <= 7; f++) {
        attacks |= (1ULL << (trgt * 8 + f));

        if ((1ULL << (trgt * 8 + f)) & block)
            break;
    }
    
    for (f = trgf - 1; f >= 0; f--) {
        attacks |= (1ULL << (trgt * 8 + f));

        if ((1ULL << (trgt * 8 + f)) & block) {
            break;
        }
    }

    return attacks;
}

void init_leap_attacks() {
    // loop over 64 b squares
    for (int square = 0; square < 64; square++) {
        pawn_attack[white][square] = mask_panwn_attack(white, square);
        pawn_attack[black][square] = mask_panwn_attack(black, square);

        knight_attack[square] = mask_knight_attack(square);

        king_attack[square] = mask_king_attack(square);
    }
}

U64 set_occupancy(int index, int bits_in_mask, U64 attack_mask) {
    U64 occupancy = 0ULL;

    for (int count = 0; count < bits_in_mask; count++) {
        int square = get_lsb_index(attack_mask);
        
        pop_bit(attack_mask, square);

        if (index & (1 << count))
            occupancy |= (1ULL << square);
    }

    return occupancy;
}

int main() {
    init_leap_attacks();

    U64 attack_mask = mask_bishop_attack(d4);

    for (int index = 0; index < 100; index++){
        print_bitboards(set_occupancy(index, count_bits(attack_mask), attack_mask));
        
        getchar();
    }

    return 0;
}
