#pragma once
#include <QObject>
#include <QVector>
#include <QPair>
#include "gameengine.h"
#include "aiplayer.h"

class ChessViewModel : public QObject {
    Q_OBJECT
        Q_PROPERTY(QVector<QVector<QString>> boardData READ boardData NOTIFY boardChanged)
        Q_PROPERTY(QString currentPlayer READ currentPlayer NOTIFY currentPlayerChanged)
        Q_PROPERTY(bool gameOver READ gameOver NOTIFY gameOverChanged)

public:
    enum class GameMode { TwoPlayer, PlayerVsAI };

    explicit ChessViewModel(QObject* parent = nullptr);

    // 属性
    QVector<QVector<QString>> boardData() const;
    QString currentPlayer() const;
    bool gameOver() const;

    // Getter（固定返回默认值）
    int selectedRow() const { return -1; }
    int selectedCol() const { return -1; }
    QVector<QPair<int, int>> validMoves() const { return {}; }

    // 命令（中期仅保留接口，实现为空）
    Q_INVOKABLE void cellClicked(int row, int col);
    Q_INVOKABLE void resetGame();
    Q_INVOKABLE void setGameMode(GameMode mode, AIDifficulty difficulty = AIDifficulty::Normal);
    Q_INVOKABLE void undoLastMove();

signals:
    void boardChanged();
    void currentPlayerChanged();
    void gameOverChanged();
    void validMovesChanged(int fromRow, int fromCol, QVector<QPair<int, int>> moves);
    void statusMessage(QString msg);
    void undoRejected(QString msg);

private:
    void updateBoardData();
    GameEngine engine;
    GameMode gameMode = GameMode::TwoPlayer;

    QString pieceToString(const std::optional<Piece>& p) const;
};
