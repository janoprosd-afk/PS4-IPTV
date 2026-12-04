# V7 Player ES-LATAM — respaldo de progreso
Fecha del respaldo: 2026-12-04

## Punto de recuperación
- Repositorio: https://github.com/janoprosd-afk/PS4-IPTV
- Rama de trabajo: `feature/es-latam`
- Rama de respaldo: `backup/2026-12-04-progress`
- Commit guardado: `c63238002419c55c93382d23e040eaf55831ad36`
- Código fuente descargable en el commit guardado: https://github.com/janoprosd-afk/PS4-IPTV/archive/c63238002419c55c93382d23e040eaf55831ad36.zip

## Estado comprobado
- GitHub Actions de compilación del PKG: correcto para el commit guardado.
  https://github.com/janoprosd-afk/PS4-IPTV/actions/runs/47440492312
- Artefacto de compilación asociado: `v7-player-es-latam-0.5.2` (artefacto de Actions, ZIP que contiene el paquete).
- Las pruebas host no pasan todas: hay un fallo en `i18n_screens_do_not_hardcode_text`, en `tests/host/test_i18n.cpp:412`. La mayoría de las comprobaciones registradas pasan, pero este fallo debe corregirse y repetirse la prueba.
  https://github.com/janoprosd-afk/PS4-IPTV/actions/runs/47440492251
- La compilación correcta no equivale a una prueba real del PKG en una PS4 física.

## Funciones existentes en el punto guardado
- Interfaz en español latino en la rama de trabajo.
- Opciones de geometría/aspecto y selector de calidad HLS presentes en el proyecto.
- Perfiles de mejora de imagen discretos existentes (Off, Soft, Strong, Cinema, Vivid) mediante contraste/saturación/gamma.
- Ajustes de brillo para modo descanso existentes con niveles discretos.
- Opción de pantalla negra y temporizador presentes en el trabajo previo.

## Solicitudes pendientes; NO se consideran implementadas en este respaldo
1. Controles de imagen continuos de 0 a 100 (brillo, contraste, saturación, gamma y tono).
2. Perfil Fútbol exclusivo para partidos.
3. Perfiles base Cine, TV vivo y Natural+ refinables.
4. Tres espacios independientes de dispositivo: Samsung principal y dos dispositivos adicionales.
5. Exportar/importar un archivo de respaldo de configuraciones, con validación y recuperación segura.
6. Verificar que los cambios se apliquen correctamente en Live TV y VOD y no alteren aspecto, audio, temporizador ni otras opciones existentes.
7. Corregir el fallo del test de internacionalización y volver a ejecutar las pruebas.

## Cómo recuperar este punto
- Abrir la rama `backup/2026-12-04-progress` para recuperar el código tal como estaba en el commit guardado.
- También se puede descargar el ZIP del código desde el enlace del commit anterior.
- Para seguir desarrollando, comparar este punto de respaldo con `feature/es-latam` antes de integrar cambios posteriores.
- Guardar una copia del ZIP fuera de GitHub (por ejemplo, en un PC o USB). Una rama dentro del mismo repositorio protege frente a errores de desarrollo, pero no protege por sí sola si desaparece el repositorio completo.

## Próximos pasos recomendados
1. Descargar el ZIP de código y conservarlo fuera de GitHub.
2. Descargar el artefacto de Actions si hace falta conservar el PKG de esta compilación.
3. Corregir el fallo de internacionalización.
4. Implementar las funciones de imagen y respaldo pendientes en cambios pequeños y verificables.
