idf_component_register(SRCS "main.c"
                    INCLUDE_DIRS "."
                    REQUIRES sniffer detector test webService common)
