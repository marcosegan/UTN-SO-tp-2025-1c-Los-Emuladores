#include <utils/hello.h>

int main(int argc, char* argv[]) {
    saludar("cpu");

    t_log *logger = iniciar_logger("cpu.log","CPU");
    t_config *config = iniciar_config("cpu.cfg", logger);
    
    log_destroy(logger);
    config_destroy(config);
    return 0;
}