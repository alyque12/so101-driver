#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <termios.h>

int error_out(const char *s, int fd) {
	perror(s);
	close(fd);
	return 1;
}

int main() {
	int r;

	const char* pathname = "/dev/serial/by-id/usb-1a86_USB_Single_Serial_5CE5118872-if00";

	int fd = open(pathname, O_RDWR | O_NOCTTY);

	if (fd == -1) {
		return error_out("open failed", fd);
	}

	struct termios settings;

	r = tcgetattr(fd, &settings);

	if (r == -1) {
		return error_out("tcgetattr failed", fd);
	}

	cfmakeraw(&settings);
	int ispeed = cfsetispeed(&settings, B1000000);
	int ospeed = cfsetospeed(&settings, B1000000);

	if (ispeed != 0 || ospeed != 0) {
		return error_out("ispeed or ospeed failed", fd);
	}

	settings.c_cflag |= CREAD;
	settings.c_cflag |= CLOCAL;

	r = tcsetattr(fd, TCSANOW, &settings);
	if (r == -1) {
		return error_out("tcsetattr failed", fd);
	}

	r = tcflush(fd, TCIOFLUSH);
	if (r == -1) {
		return error_out("tcflush failed", fd);
	}

	r = tcgetattr(fd, &settings);
	if (r == -1) {
		return error_out("tcgetattr failed", fd);
	}

	if (cfgetospeed(&settings) != B1000000) {
		return error_out("speed set failed", fd);
	}

	if ((settings.c_cflag & (CREAD | CLOCAL)) != (CREAD | CLOCAL)) {
		return error_out("cflag set failed", fd);
	}

	close(fd);
	return 0;
}
