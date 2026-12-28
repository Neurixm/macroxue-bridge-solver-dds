// Standalone exhaustive check of the internal suit tables. Build without BMI2.
#ifdef __BMI2__
#error "Disable BMI2 to test software bit extraction"
#endif
#include "../solver.cc"
#include <cstdio>

int main() {
  for (unsigned mask = 0; mask < (1U << NUM_RANKS); ++mask) {
    // Score the same subset in all suits, including the highest card bits.
    Cards cards;
    int points = 0;
    for (int suit = 0; suit < NUM_SUITS; ++suit) {
      for (int rank = TWO; rank <= ACE; ++rank) {
        if (!(mask & (1U << rank))) continue;
        cards.Add(CardOf(suit, rank));
        if (rank > TEN) points += rank - TEN;
      }
    }
    if (cards.Points() != points) {
      std::fprintf(stderr, "Point mismatch for mask %u\n", mask);
      return 1;
    }
    for (unsigned bits = 0; bits < (1U << NUM_RANKS); ++bits) {
      if (PackBits<4>(bits, mask) != PackBits<6>(bits, mask) ||
          UnpackBits<4>(bits, mask) != UnpackBits<6>(bits, mask)) {
        std::fprintf(stderr, "Suit mismatch for mask %u and bits %u\n", mask, bits);
        return 1;
      }
    }
  }
  std::puts("All suit masks and values matched in both directions.");
}
