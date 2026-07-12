#pragma once
#include "chessboard.h"
#include "piecetypes.h"
#include <vector>
#include <utility>

class GameEngine {
public:
    GameEngine();

    void resetGame();
    PieceColor currentPlayer() const;
    void switchPlayer();
    bool isGameOver() const;
    const ChessBoard& board() const;

    // 中期只保留接口，实现均为空或简单返回
    std::vector<std::pair<int, int>> getValidMoves(int row, int col) const;
    std::vector<Move> getAllValidMoves(PieceColor color) const;
    bool makeMove(const Move& move);
    bool isInCheck(PieceColor color) const;
    bool isCheckmate(PieceColor color) const;

private:
    std::vector<std::pair<int, int>> getValidMovesForColor(int row, int col, PieceColor color) const;
    bool hasAnyLegalMoves(PieceColor color) const;
    ChessBoard board_;
    PieceColor currentTurn_;
    bool gameOver_;
    std::pair<int, int> findKing(PieceColor color) const;
    bool moveLeavesKingInCheck(const Move& move, PieceColor moverColor) const;
};
