#pragma once

#include <QSlider>
#include <QMouseEvent>
#include <QStyle>
#include <QStyleOptionSlider>
#include <QPainter>
#include <QColor>
#include <QString>
#include <QDebug>

class VideoSlider : public QSlider {
    Q_OBJECT
    // colors of the optional text, settable from the stylesheet (qproperty-textColor: ...)
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(QColor textColorFilled READ textColorFilled WRITE setTextColorFilled)
public:
    VideoSlider(QWidget *parent = nullptr);
    // optional text drawn centered inside the bar
    void setText(const QString &text);
    QColor textColor() const { return mTextColor; }
    void setTextColor(const QColor &c) { mTextColor = c; update(); }
    QColor textColorFilled() const { return mTextColorFilled; }
    void setTextColorFilled(const QColor &c) { mTextColorFilled = c; update(); }
protected:
    void paintEvent(QPaintEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
signals:
    void sliderMovedX(int);
private:
    void setValueAtCursor(QPoint pos);
    QString mText;
    QColor mTextColor, mTextColorFilled;
};
