#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    // Inicializa syslog con facility LOG_USER
    openlog("writer", LOG_PID, LOG_USER);

    // Validar número de argumentos
    if (argc != 3) {
        syslog(LOG_ERR, "Usage: %s <writefile> <writestr>", argv[0]);
        closelog();
        return 1;
    }

    const char *filepath = argv[1];
    const char *writestr = argv[2];

    // Abrir (o crear) el archivo para escritura, truncando si ya existe
    int fd = open(filepath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        syslog(LOG_ERR, "Error opening file %s: %m", filepath);
        closelog();
        return 1;
    }

    // Escribir la cadena en el archivo
    ssize_t len = strlen(writestr);
    ssize_t written = write(fd, writestr, len);
    if (written == -1 || written != len) {
        syslog(LOG_ERR, "Error writing to file %s: %m", filepath);
        close(fd);
        closelog();
        return 1;
    }

    // Mensaje de debug requerido
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, filepath);

    // Cerrar archivo y syslog
    if (close(fd) == -1) {
        syslog(LOG_ERR, "Error closing file %s: %m", filepath);
        closelog();
        return 1;
    }

    closelog();
    return 0;
}
