#include "os2keys.h"
#include <QtWidgets>
#include <QApplication>

#include "gomoku.h"

QTextStream cout(stdout);

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	new Os2Keys(&a);
	Gomoku w;
	w.show();
	a.connect(&a, SIGNAL(lastWindowClosed()), &a, SLOT(quit()));
	return a.exec();
}
