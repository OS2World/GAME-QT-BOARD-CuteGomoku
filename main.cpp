#include "os2keys.h"
#include <QtWidgets>
#include <QApplication>

#include "gomoku.h"
#include "zoomview.h"

QTextStream cout(stdout);

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	new Os2Keys(&a);
	Gomoku w;
	ZoomView view(&w, 1.0);   // scaled and centred in full screen
	view.show();
	a.connect(&a, SIGNAL(lastWindowClosed()), &a, SLOT(quit()));
	return a.exec();
}
