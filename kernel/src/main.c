#include <utils/hello.h>


int main(int argc, char* argv[]) {
    saludar("kernel");
    t_list *lista = list_create();

    iniciar_logger("kernel.log","KERNEL");
    t_config *config = iniciar_config("kernel.cfg");
    
    log_destroy(logger);
    config_destroy(config);
    return 0;
}

/*void terminar_programa(int conexion, t_log* logger, t_config* config){
	log_destroy(logger);
    config_destroy(config);*/
