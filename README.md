# Robotics Control System

Un sistema de control integral para gestionar múltiples tipos de robots especializados con diferentes capacidades, fallos específicos y características de reparación.

## 🎯 Características Principales

- **Sistema de Excepciones Personalizado**: Manejo robusto de errores específicos por tipo de robot
- **Múltiples Tipos de Robots**: DeliveryRobot, MaintenanceRobot y SecurityRobot con comportamientos únicos
- **Gestión de Tareas**: Seguimiento de tareas completadas por cada robot
- **Sistema de Reparación**: Restauración de batería, integridad mecánica y temperatura
- **Logging de Errores**: Registro automático de errores en archivo con timestamp
- **Control Centralizado**: Centro de control para orquestar múltiples robots

## 📁 Estructura del Proyecto

```
├── Robot.hpp                    # Clase base abstracta
├── DeliveryRobot.hpp/.cpp      # Robot de entrega (con batería)
├── MaintenanceRobot.hpp/.cpp   # Robot de mantenimiento (integridad mecánica)
├── SecurityRobot.hpp/.cpp      # Robot de seguridad (temperatura)
├── Exceptions.hpp/.cpp         # Sistema de excepciones personalizado
├── RobotControlCenter.hpp/.cpp # Centro de control
├── main.cpp                     # Programa principal
└── error_log.txt               # Log de errores (generado al ejecutar)
```

## 🤖 Tipos de Robots

### DeliveryRobot
- **Parámetro**: `batteryLevel` (0-100%)
- **Tarea**: Entrega de paquetes
- **Fallo**: Lanza `BatteryLowException` si batería < 20%
- **Costo de Tarea**: Reduce batería en 10%
- **Reparación**: `repairBattery()` restaura 50 puntos

### MaintenanceRobot
- **Parámetro**: `mechanicalIntegrity` (0-100%)
- **Tarea**: Realizar mantenimiento
- **Fallo**: Lanza `MechanicalFailureException` si integridad < 30%
- **Costo de Tarea**: Reduce integridad en 15%
- **Reparación**: `repairIntegrity()` restaura 30 puntos

### SecurityRobot
- **Parámetro**: `temperature` (°C)
- **Tarea**: Vigilancia de seguridad
- **Fallo**: Lanza `OverheatException` si temperatura > 85°C
- **Costo de Tarea**: Aumenta temperatura en 12°C
- **Reparación**: `repairTemperature()` reduce 15°C

## 🔧 Sistema de Excepciones

### Jerarquía de Excepciones
```
std::exception
└── RobotException (clase base personalizada)
    ├── BatteryLowException
    ├── MechanicalFailureException
    └── OverheatException
```

### Características
- Método `what()` sobrescrito para retornar mensajes de error
- Constructores que aceptan mensajes personalizados
- Logging automático en consola y archivo

## 📋 Compilación y Ejecución

### Compilar
```bash
g++ *.cpp -o roboticsControllerSystem
```

### Ejecutar
```bash
./roboticsControllerSystem
```

### Ver Log de Errores
```bash
cat error_log.txt
```

## 📊 Flujo de Ejecución

1. **Inicialización**: Crear RobotControlCenter con capacidad
2. **Creación de Robots**: Instanciar diferentes tipos de robots
3. **Agregar Robots**: Añadir robots al centro de control
4. **Primera Ronda de Tareas**: Ejecutar `executeAllRobotTasks()`
5. **Mostrar Resumen**: Cantidad de tareas completadas
6. **Reparación**: Ejecutar `repairAllRobots()`
7. **Segunda Ronda de Tareas**: Ejecutar `executeAllRobotTasks()` nuevamente
8. **Resumen Final**: Mostrar totales finales

## 📈 Ejemplo de Salida

```
RobotControlCenter initialized with capacity: 5
DeliveryRobot is delivering.
Delivery done. Battery level: 40%
MaintenanceRobot is performing maintenance.
Maintenance done. Mechanical integrity: 65%
SecurityRobot is performing surveillance.
Surveillance done. Temperature: 87°C
[ERROR] Temperature too high to perform surveillance.

=== Task Completion Summary (Round 1) ===
DeliveryBot1: 1 tasks completed
DeliveryBot2: 0 tasks completed
MaintenanceBot1: 1 tasks completed
MaintenanceBot2: 0 tasks completed
SecurityBot1: 0 tasks completed

=== Repairing All Robots ===
DeliveryRobot battery repaired to: 100%
MaintenanceRobot integrity repaired to: 95%
SecurityRobot temperature cooled to: 72°C

=== Executing Tasks Again (After Repair) ===
...
```

## 🎓 Conceptos Implementados

- **Herencia y Polimorfismo**: Clases derivadas de Robot con comportamientos específicos
- **Manejo de Excepciones**: Try-catch con múltiples bloques especializados
- **Métodos Virtuales**: `performTask()` sobrescrito en cada robot
- **Casting Dinámico**: `dynamic_cast` para identificar tipos de robots en reparación
- **Gestión de Archivos**: Escritura de logs con timestamps
- **Contenedores STL**: `std::vector` para gestionar colecciones de robots

## 🔐 Características de Seguridad

- Validación de entrada (capacidad positiva)
- Manejo robusto de excepciones
- Logging de todos los errores
- Límites de parámetros (min/max automático en reparaciones)

## 📝 Notas

- Los errores se registran tanto en consola como en `error_log.txt`
- Las reparaciones tienen límites máximos automáticos (100% batería/integridad, 30°C mínimo para temperatura)
- El sistema continúa ejecutando incluso si un robot falla

---

**Proyecto**: Sistema de Control de Robots  
**Lenguaje**: C++  
**Estándar**: C++11 o superior
