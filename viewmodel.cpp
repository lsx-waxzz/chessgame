#include "viewmodel.h"
#include <map>

ChessViewModel::ChessViewModel(QObject* parent) : QObject(parent) {
    updateBoardData();
}

QVector<QVector<QString>> ChessViewModel::boardData() const {
    QVector<QVector<QString>> data(10, QVector<QString>(9));
    for (int r = 0; r < 10; ++r)
        for (int c = 0; c < 9; ++c)
            data[r][c] = pieceToString(engine.board().pieceAt(r, c));
    return data;
}

QString ChessViewModel::currentPlayer() const {
    return engine.currentPlayer() == PieceColor::Red ? "红方" : "黑方";
}

bool ChessViewModel::gameOver() const {
    return engine.isGameOver();
}

void ChessViewModel::setGameMode(GameMode mode, AIDifficulty difficulty) {
    gameMode = mode;
    resetGame();  // 重置并更新界面
}

void ChessViewModel::resetGame() {
    engine.resetGame();
    updateBoardData();
    emit boardChanged();
    emit currentPlayerChanged();
    emit gameOverChanged();
    emit validMovesChanged(-1, -1, {});
}

void ChessViewModel::undoLastMove() {
    // 中期不实现
}

void ChessViewModel::cellClicked(int row, int col) {
    // 中期不实现
}

void ChessViewModel::updateBoardData() {
    emit boardChanged();
}

QString ChessViewModel::pieceToString(const std::optional<Piece>& p) const {
    if (!p) return "";
    static const std::map<std::pair<PieceColor, PieceType>, QString> map{
        {{PieceColor::Red, PieceType::King}, "帅"},
        {{PieceColor::Red, PieceType::Advisor}, "仕"},
        {{PieceColor::Red, PieceType::Elephant}, "相"},
        {{PieceColor::Red, PieceType::Knight}, "馬"},
        {{PieceColor::Red, PieceType::Rook}, "車"},
        {{PieceColor::Red, PieceType::Cannon}, "炮"},
        {{PieceColor::Red, PieceType::Pawn}, "兵"},
        {{PieceColor::Black, PieceType::King}, "将"},
        {{PieceColor::Black, PieceType::Advisor}, "士"},
        {{PieceColor::Black, PieceType::Elephant}, "象"},
        {{PieceColor::Black, PieceType::Knight}, "马"},
        {{PieceColor::Black, PieceType::Rook}, "车"},
        {{PieceColor::Black, PieceType::Cannon}, "砲"},
        {{PieceColor::Black, PieceType::Pawn}, "卒"}
    };
    return map.at({ p->color, p->type });
}