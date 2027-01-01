/* zoomview.h - shows a game whose layout is fixed in pixels at any size (public domain).
 *
 * The game's top-level widget is embedded in a view that scales it, keeping its
 * proportions and centring it: in a window (factor times the original size, as far
 * as the screen allows) and in full screen.  Mouse and keyboard reach the game as
 * before.  No moc needed. */
#ifndef ZOOMVIEW_H
#define ZOOMVIEW_H
#include <QApplication>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QResizeEvent>
#include <QScreen>
#include <QTimer>

class ZoomView : public QGraphicsView
{
public:
	ZoomView(QWidget *content, qreal factor) : m_content(content), m_factor(factor)
	{
		setScene(new QGraphicsScene(this));
		setFrameStyle(QFrame::NoFrame);
		setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
		setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
		setAlignment(Qt::AlignCenter);
		setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
		setBackgroundBrush(QColor(40, 40, 40));
		setWindowTitle(content->windowTitle());
		setWindowIcon(content->windowIcon());
		m_proxy = scene()->addWidget(content);
		content->show();
		content->installEventFilter(this);
		m_proxy->setFocus();
		fitWindow();
	}

	/* the game may live on the caller's stack: give it back before the scene goes */
	~ZoomView() override
	{
		m_content->removeEventFilter(this);
		m_content->hide();
		m_proxy->setWidget(nullptr);
	}

protected:
	void resizeEvent(QResizeEvent *event) override
	{
		QGraphicsView::resizeEvent(event);
		fitContent();
	}

	bool eventFilter(QObject *watched, QEvent *event) override
	{
		/* the game changed its own size (another board or skin) */
		if (watched == m_content && event->type() == QEvent::Resize)
			QTimer::singleShot(0, this, [this] {
				if (!isFullScreen() && !isMaximized())
					fitWindow();
				fitContent();
			});
		return QGraphicsView::eventFilter(watched, event);
	}

private:
	void fitWindow()
	{
		const QSizeF size = m_content->size();
		const QSize screen = QGuiApplication::primaryScreen()->availableSize() - QSize(16, 48);
		const qreal scale = qMin(m_factor, qMin(screen.width() / size.width(), screen.height() / size.height()));
		resize((size * scale).toSize());
	}

	void fitContent()
	{
		const QSizeF size = m_content->size();
		if (size.isEmpty())
			return;
		const qreal scale = qMin(viewport()->width() / size.width(), viewport()->height() / size.height());
		setSceneRect(QRectF(m_proxy->pos(), size));
		setTransform(QTransform::fromScale(scale, scale));
		centerOn(m_proxy->pos() + QPointF(size.width() / 2, size.height() / 2));
	}

	QWidget *m_content;
	QGraphicsProxyWidget *m_proxy;
	qreal m_factor;
};
#endif
