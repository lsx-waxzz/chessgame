#pragma once
#include <vector>
#include <optional>
#include <utility>
#include "piecetypes.h"

class ChessBoard {
public:
    ChessBoard();

    const std::optional<Piece>& pieceAt(int row, int col) const;
    void setPiece(int row, int col, const std::optional<Piece>& piece);
    void clearPiece(int row, int col);
    void resetBoard();

    // 中期保留接口，但实现为空（不生成走法）
    std::vector<std::pair<int, int>> rawMoves(int row, int col) const;
    bool inBoard(int r, int c) const;

private:
    std::vector<std::vector<std::optional<Piece>>> board;
};
