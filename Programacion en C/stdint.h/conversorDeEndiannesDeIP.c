/*

Este programa une las estructuras empaquetadas (union), punteros y las funciones
de <arpa/inet.h> para inspeccionar cómo se invierten los bytes físicamente en la
RAM al preparar una dirección IP para viajar por la red.

*/

#include <arpa/inet.h> // Libreria estandar para htonl() y ntohl()
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>

// Union para observar los 4 bytes en crudo y el entero de 32 bits al mismo
// tiempo
union uInspectorIP {

  uint32_t u32RawAdress;
  uint8_t u8Octetos[4];
};

// Función para imprimir como estan acomodados físicamente los byte en la ram
void vfPrintMemory(union uInspectorIP uDato);

int main(void) {

  union uInspectorIP uMyIP;
  union uInspectorIP uIPRed;
  union uInspectorIP uIPRecovered;

  // 1) Primero cargamos la ip 192.168.1.50 en hexadecimal C0 . A8 . 01 . 32
  uMyIP.u32RawAdress = 0xC0A80132;

  printf(" * Little Endian - Host Byte Order: 0x%08X\n", uMyIP.u32RawAdress);
  // Imprimimos su orden fisico en ram tanto en hexadecimal como en decimal
  vfPrintMemory(uMyIP);

  // 2) Conversión de Host(little endian) a Red (big endian)
  uIPRed.u32RawAdress = htonl(uMyIP.u32RawAdress);

  printf("\n * Big Endian - Network Byte Order: 0x%08X\n", uIPRed.u32RawAdress);

  vfPrintMemory(uIPRed);

  //  Ahora el MSB esta en el indice [0]
  // 3) Simulamos que recibimos la ip en big endian y la volvemos a convertir a
  // little endian
  printf("\n *Recuperada de la Red a PC (ntohl): ");

  uIPRecovered.u32RawAdress = ntohl(uIPRed.u32RawAdress);

  printf("0x%08X\n", uIPRecovered.u32RawAdress);

  vfPrintMemory(uIPRecovered);

  return 0;
}

void vfPrintMemory(union uInspectorIP uDato) {

  printf("Orden físico en ram (Bytes del 0 al 3): ");
  for (int i = 0; i < 4; i++) {

    printf("[0x%02X]", uDato.u8Octetos[i]);
  }

  printf("\n Lectura secuencial en decimal: %d.%d.%d.%d ", uDato.u8Octetos[0],
         uDato.u8Octetos[1], uDato.u8Octetos[2], uDato.u8Octetos[3]);
}