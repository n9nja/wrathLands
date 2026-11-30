/*

Wrath Lands - An ASCII Adventure Game
Copyright (C) 2018  Charles Hancock

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Affero General Public License as published
by the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

#ifndef WRATHLANDS_PLATFORM_H
#define WRATHLANDS_PLATFORM_H

// Small platform layer so the game builds and runs on Windows and
// POSIX systems (Linux, macOS) alike. Windows keeps using conio.h;
// POSIX uses termios to read a single keypress without waiting for
// Enter, with a plain getchar() fallback when stdin is not a terminal.

#ifdef _WIN32
#include <conio.h>
#else
#include <cstdio>
#include <termios.h>
#include <unistd.h>
#endif

// Read one keypress immediately (no Enter needed, no echo).
inline int getKey()
{
#ifdef _WIN32
	return _getch();
#else
	if (!isatty(STDIN_FILENO)) {
		// Not a terminal (piped or redirected stdin): fall back to getchar().
		return getchar();
	}
	struct termios oldt, newt;
	if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
		return getchar();
	}
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	int ch = getchar();
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	return ch;
#endif
}

// Portable replacement for system("PAUSE"): prompt, then wait for a key.
inline void pauseGame()
{
	printf("Press any key to continue . . .");
	fflush(stdout);
	getKey();
	printf("\n");
}

#endif // WRATHLANDS_PLATFORM_H
