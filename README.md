# TinyEmu

**Copia no comercial de Tinydroid 0.11.5 con privacidad reforzada**, destinada a ejecutar aplicaciones Android de confianza en Windows 11 (x64). Es una capa de compatibilidad para Android 11: no ejecuta un teléfono completo ni requiere virtualización para su funcionamiento normal.

Base verificable: [zhinea/tinydroid v0.11.5](https://github.com/zhinea/tinydroid/tree/v0.11.5), commit `eb23f982ce6aef157e8b3925f749aabb4f24c031`. Los créditos, la licencia original y las licencias de terceros se conservan. No es una versión oficial del proyecto original.

## Privacidad por defecto

- Se retiraron el remitente de telemetría, el acumulador de estadísticas, la identificación aleatoria persistente, la clasificación de fallos para los reportes y la clave de compilación del servicio de estadísticas. No existe un ajuste que pueda reactivar esa función.
- La red del dispositivo comienza activada y ADB permanece desactivado. El botón de red permite apagar Internet durante la sesión y solicita confirmación antes de volver a activarlo. Cada nuevo inicio vuelve a tener red.
- Con `--no-net` se inicia sin red (se puede reactivar desde el botón). Con `--offline` la red permanece bloqueada durante la sesión, incluso si se especifica `--net`. Sin red, tampoco se inicia el navegador integrado ni se solicita abrir enlaces externos.
- ADB se habilita únicamente con `--adb`. Escucha en localhost, no en toda la red; no es un puerto autenticado y debe reservarse para desarrollo.
- Se eliminaron opciones que relajaban el aislamiento del navegador y deshabilitaban determinadas protecciones contra phishing y filtración de contraseñas. Se conservan los perfiles independientes y la desactivación del guardado de contraseñas.
- Las carpetas del computador solo se comparten al pedirlo con `--share`; arrastrar archivos a la ventana y pegar texto siguen siendo acciones explícitas.
- Los diagnósticos necesarios para ejecutar aplicaciones (RAM, FPS, registros locales, etc.) se mantienen; no se envían mediante telemetría de TinyEmu.

**Importante:** TinyEmu no es un sandbox para malware. No proporciona el aislamiento de un Android completo en una máquina virtual. No ejecutes APK desconocidas, no lo ejecutes como administrador, ni desactives el antivirus. Las APK y el navegador pueden contactar sus propios servidores y servicios de la red local mientras Internet está habilitado. La ausencia del emisor de telemetría no equivale a una certificación de seguridad.

Consulta [privacidad](docs/privacy.md), [seguridad](SECURITY.md) y [guía original adaptada](docs/usage.md).

## Windows 11

Descarga la última versión publicada en [Releases](https://github.com/javierpuertomontt/TinyEmu/releases/latest). Cada versión se publica solo después de superar las comprobaciones de compilación, ejecución, instalación y conservación de datos en CI.

- **Instalador `TinyEmu-v0.11.5-Setup-Windows-x64.exe`**: instalación completa para Windows x64, sin permisos de administrador ni descargas adicionales durante la instalación. La ubicación predeterminada es `%LOCALAPPDATA%\Programs\TinyEmu`. Crea un acceso directo en Inicio, con opción de Escritorio. Para actualizar, ejecuta el nuevo instalador sobre la misma carpeta; conserva las aplicaciones y configuraciones. El desinstalador no elimina los datos creados por el usuario.
- **Portable `TinyEmu-v0.11.5.zip`**: contiene el ejecutable y su imagen Android. Extrae toda la carpeta en una ubicación nueva, sin reutilizar el almacenamiento de Tinydroid.

Abre TinyEmu y arrastra una APK que conozcas. La instalación no necesita la aplicación de Tinydroid original. Puedes consultar la compilación y las comprobaciones en [Actions](https://github.com/javierpuertomontt/TinyEmu/actions).

- Doble clic: con Internet, sin ADB.
- Botón de red, debajo de la pantalla: activar o desactivar Internet durante la sesión. Las apps con WebView necesitan que esté activado.
- Opcional desde PowerShell en la carpeta extraída:

```powershell
.\TinyEmu-v0.11.5.exe --no-net
.\TinyEmu-v0.11.5.exe --offline
.\TinyEmu-v0.11.5.exe --adb
```

Puedes comprobar el SHA-256 del ZIP utilizando `Get-FileHash -Algorithm SHA256` y comparándolo con el archivo `SHA256SUMS` de la versión publicada. No se proporciona una firma Authenticode; no ignores alertas de Defender. Una coincidencia de hash solo verifica la integridad respecto del artefacto, no certifica que sea seguro.

## Compilación

La compilación Windows se hace desde el código fuente usando el flujo de GitHub Actions, con dependencias bloqueadas por `Cargo.lock`, los hashes del instalador de Zig y las acciones fijadas a revisiones específicas. El flujo no inyecta claves de estadísticas. Solo el trabajo final de publicación, tras todas las pruebas, usa el token temporal de GitHub con permiso de escritura en el repositorio para crear la Release. El resto de los trabajos tienen permisos de lectura.

Para ejecutar Linux, construir desde fuente o entender la arquitectura original, consulta [docs/building.md](docs/building.md) y [docs/architecture.md](docs/architecture.md). Los nombres internos `tinydroid` se conservan por compatibilidad con el motor e imagen Android.

## Licencia y atribución

Copyright The Tinydroid Authors (https://github.com/zhinea/tinydroid). Modificaciones de TinyEmu para uso no comercial. La licencia PolyForm Noncommercial 1.0.0 permite los usos no comerciales indicados en [LICENSE](LICENSE). El uso comercial necesita autorización/licencia del autor original. Consulta [NOTICE](NOTICE) para las dependencias y sus licencias. Android es una marca de Google; TinyEmu no está afiliado a Google ni al autor original.
