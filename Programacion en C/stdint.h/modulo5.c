/*

Módulo 5: Endianess (Orden de bytes) y conversión de red

El Endianness define el orden secuencial en el que un procesador almacena en la
memoria RAM los tipos de datos que ocupan más de un byte (como uint16_t,
uint32_t o uint64_t).

1-. Valor poscicional: MSB y LSB

En un número de multiples bytes, la importancia de cada byte no depende del
número escrito en él, sino de la posición que ocupa (igual que el número decimal
1,144) donde el 11 inicial vale 1,100 y el 44 final solo vale 44.

Tomando un entero de 32 bits (4 bytes) en hexadecimal: 0x11223344

    * MSB (Most Significant Byte - Byte Más Significativo): Es el byte situado
    más a la izquierda (0x11). Aporta el mayor peso matemático al valor total
    (0x11000000). Si este byte se altera, el número cambia drásticamente.

    * LSB (Least Significant Byte - Byte Menos Significativo): Es el byte
    situado más a la derecha (0x44). Representa las unidades más pequeñas
    (0x00000044).

2-. Arquitecturas: Big Endian vs Little Endian

La memoria RAM es como una fila de casillas enumeradas que crece desde las
direcciones más bajas (0x00) hacia las más altas (0x03). El Endianness dicta qué
extremo del número (0x11223344) entra primero en la casilla 0x00.

    * Big Endian (Empieza por el Grande - MSB): Guarda el byte más significativo
    en la dirección de memoria más baja. Es el orden natural de lectura humana
    (de izquierda a derecha).

        ~ Dónde se usa: Es el estándar obligatorio en todos los protocolos de
        red TCP/IP (por eso también se le llama Network Byte Order), además de
        procesadores de routers y arquitecturas específicas como SPARC o PowerPC
        antiguos.

    * Little Endian (Empieza por el Pequeño - LSB): Guarda el byte menos
    significativo en la dirección de memoria más baja. En un volcado de memoria
    (hex dump), los bytes parecen estar escritos al revés.

        ~ Dónde se usa: Es el estándar en casi todos los procesadores modernos
        de computadoras y laptops: x86 y x86_64 (Intel, AMD) y la mayoría de
        implementaciones ARM actuales. A nivel de hardware (circuitos de la
        ALU), permite sumar y multiplicar más rápido empezando desde las
        unidades.

    Comparación en memoria RAM para 0x11223344:

    Dirección RAM   Big Endian (Red)    Little Endian (x86_64)

    0x00            0x11 (MSB)          0x44 (LSB)

    0x01            0x22                0x33

    0x02            0x33                0x22

    0x03            0x44 (LSB)          0x11 (MSB)

3-. Funciones de conversión de Red arpa/inet.h

Como una computadora Intel/AMD trabaja en Little Endian (Host Byte Order) pero
Internet exige Big Endian (Network Byte Order), enviar un entero crudo por un
socket sin convertirlo provoca que el receptor lea los bytes invertidos. En
Linux y sistemas POSIX se utiliza la librería <arpa/inet.h>:

    * htonl(uint32_t hostlong) (Host TO Network Long): Convierte un entero de 32
    bits (como una IPv4) del orden del procesador al orden de red.

    * ntohl(uint32_t netlong) (Network TO Host Long): Convierte un entero de 32
    bits que llegó de la red al orden nativo del procesador.

    * htons(uint16_t hostshort) y ntohs(uint16_t netshort): Hacen exactamente lo
    mismo pero para enteros cortos de 16 bits (short), usados para los puertos
    de red (ej. puerto 80 o 443).


*/