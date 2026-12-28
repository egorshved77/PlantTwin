/**
 * @file logger.h
 * @brief Nagłówek systemu logowania aplikacji.
 * 
 * Definiuje funkcję inicjalizacji, która instaluje custom message handler do Qt.
 */

#pragma once

/**
 * @brief Inicjalizuje system logowania aplikacji.
 * 
 * Instaluje custom message handler, który filtruje warningi Qt
 * aby nie zasłaniały outputu.
 * Powinna być wywołana na początku main().
 */
void initializeLogger();
