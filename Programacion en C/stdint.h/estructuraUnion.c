/*

A diferencia de una estructura (struct), donde cada variable se coloca una
detrás de la otra en direcciones consecutivas de memoria, en una union todos sus
miembros comparten exactamente la misma dirección de memoria inicial. El tamaño
total en RAM de la union es únicamente el tamaño de su miembro más grande.

En programación de sistemas, drivers e ingeniería inversa, se utiliza
principalmente para tres cosas:

    * Inspección y conversión de bytes crudos (Type Punning): Permite escribir
    un dato en un formato (por ejemplo, un entero uint32_t) y leer esos mismos
    bytes físicos bajo otro tipo de dato (como un arreglo uint8_t[4]), sin tener
    que hacer operaciones matemáticas con desplazamientos de bits (>>) y
    máscaras (&). Es exactamente lo que hacemos en el Módulo 5 para ver cómo se
    ordena una IP en la memoria.

    * Registros de hardware de doble acceso: En el desarrollo de drivers, un
    registro de control de un chip suele medir 32 bits. A veces necesitas
    resetear todo el registro de golpe escribiendo 0x00000000, y otras veces
    necesitas cambiar solo un par de bits específicos. Una union que junta un
    uint32_t con un struct de campos de bits (bitfields) permite manipular el
    registro completo o por piezas sobre la misma dirección física.

    * Ahorro de RAM en protocolos o eventos: Si un paquete de red o un evento
    del sistema puede transportar o un entero o un número decimal o un código de
    4 caracteres [pero nunca todos al mismo tiempo], meterlos en una union
    garantiza que solo se reserven 4 bytes en total en lugar de sumar el tamaño
    de las tres variables.

    union RegistroHardware {
    uint32_t valor_completo; // Ocupa los 4 bytes juntos
    uint8_t  bytes[4];       // Accede a esos mismos 4 bytes uno por uno
};

¿Qué son las estructuras empaquetadas (packed)?

Por defecto, cuando declaras un struct normal, el compilador inserta bytes
vacíos invisibles llamados padding (relleno) entre tus variables. Lo hace para
alinear los datos a bloques de 4 u 8 bytes, porque los procesadores modernos
(como x86_64) leen la RAM mucho más rápido cuando los datos caen en direcciones
múltiplo de su tamaño.

Una estructura empaquetada es aquella a la que se le aplica el atributo
__attribute__((packed)) (en GCC y Clang) para prohibirle al compilador insertar
ese relleno invisible. Todos los campos quedan pegados byte tras byte, ocupando
exactamente la suma matemática de sus tipos de datos.

// Sin empaquetar: pesa 8 bytes (1 byte + 3 de padding invisible + 4 bytes)
struct CabeceraNormal {
    uint8_t  tipo; // 1 byte
    uint32_t direccion; // 4 bytes
};

// Empaquetada: pesa exactamente 5 bytes reales en la RAM
struct CabeceraEmpaquetada {
    uint8_t  tipo;
    uint32_t direccion;
} __attribute__((packed));

¿Cuándo se utilizan y cuál es su costo?

Cuándo son obligatorias: Siempre que vayas a proyectar un struct directamente
sobre bytes crudos que vienen del exterior. Por ejemplo, al leer cabeceras de
red (Ethernet, IPv4, TCP), al analizar formatos de archivos binarios en disco
(como la cabecera de un ejecutable ELF o una tabla de particiones) o al mapear
registros físicos de un periférico. Si no empaquetaras la estructura, el paquete
real de 5 bytes se desfasaría al caer sobre los 3 bytes de relleno del
compilador, corrompiendo todos los datos.

Por qué no se usan en todo el programa: Acceder a variables desalineadas obliga
a la CPU a hacer lecturas múltiples en memoria para reconstruir un solo número,
lo que reduce el rendimiento. Además, en ciertas arquitecturas estrictas (como
algunos procesadores ARM o RISC), intentar leer un uint32_t en una dirección de
memoria impar provoca que el hardware detenga el programa con un error crítico
(Alignment Fault). Por eso se reservan estrictamente para interfaces de red,
archivos binarios y hardware.

*/