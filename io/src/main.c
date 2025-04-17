#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("io");

    t_log *logger = iniciar_logger("io.log","CPU");
    t_config *config = iniciar_config("io.cfg", logger);
    
    log_destroy(logger);
    config_destroy(config);
    return 0;
}
