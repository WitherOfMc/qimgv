#include "videoslider.h"

VideoSlider::VideoSlider(QWidget *parent)
    : QSlider(parent),
      mTextColor(Qt::white),
      mTextColorFilled(Qt::black)
{
}

void VideoSlider::setText(const QString &text) {
    if(mText == text)
        return;
    mText = text;
    update();
}

// The text is drawn twice, clipped to the filled / empty part of the bar,
// so it stays readable on both backgrounds.
void VideoSlider::paintEvent(QPaintEvent *event) {
    QSlider::paintEvent(event);
    if(mText.isEmpty())
        return;
    QPainter p(this);
    p.setRenderHint(QPainter::TextAntialiasing);
    QFont f = font();
    f.setBold(true);
    f.setPixelSize(11);
    p.setFont(f);
    // the stylesheet gives the groove a 2px border + 1px margin
    QRect content = rect().adjusted(3, 3, -3, -3);
    int range = maximum() - minimum();
    int fillX = content.left();
    if(range > 0)
        fillX += static_cast<int>(static_cast<qint64>(content.width()) * (value() - minimum()) / range);
    p.setClipRect(QRect(fillX, 0, width() - fillX, height()));
    p.setPen(mTextColor);
    p.drawText(content, Qt::AlignCenter, mText);
    p.setClipRect(QRect(0, 0, fillX, height()));
    p.setPen(mTextColorFilled);
    p.drawText(content, Qt::AlignCenter, mText);
}

void VideoSlider::mousePressEvent(QMouseEvent *event) {
    if(event->button() == Qt::LeftButton) {
        event->accept();
        setValueAtCursor(event->pos());
    }
}

void VideoSlider::mouseMoveEvent(QMouseEvent *event) {
    if(event->buttons() & Qt::LeftButton) {
        event->accept();
        setValueAtCursor(event->pos());
    }
}

void VideoSlider::setValueAtCursor(QPoint pos) {
    if(orientation() == Qt::Vertical)
        setValue(minimum() + ((maximum() - minimum()) * (height() - pos.y())) / height() );
    else
        setValue(minimum() + ((maximum() - minimum()) * pos.x()) / width() );
    emit sliderMovedX(value());
}

void VideoSlider::wheelEvent(QWheelEvent *event) {
    if(mWheelEnabled)
        QSlider::wheelEvent(event);
    else
        event->accept(); // swallow it, don't change the value
}
