#include <gtk/gtk.h>
#include <string.h>
#include "funciones.h"

enum {
    COLUMNA_ID,
    COLUMNA_NOMBRE,
    COLUMNA_EDAD,
    COLUMNA_CARRERA,
    COLUMNA_CREDITOS
};

typedef struct {
    GtkWidget *window;
    GtkWidget *career_name;
    GtkWidget *career_edit;
    GtkWidget *career_view;
    GtkWidget *student_name;
    GtkWidget *student_age;
    GtkWidget *student_career;
    GtkWidget *subject_name;
    GtkWidget *subject_credits;
    GtkListStore *career_store;
    GtkListStore *student_store;
    GtkListStore *subject_store;
    Carrera carreras[MAX_REGISTROS];
    int total_carreras;
} AppState;

static void mostrarMensaje(AppState *app, GtkMessageType tipo,
                           const char *titulo, const char *mensaje) {
    GtkWidget *dialogo = gtk_message_dialog_new(
        GTK_WINDOW(app->window), GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        tipo, GTK_BUTTONS_OK, "%s", mensaje);
    gtk_window_set_title(GTK_WINDOW(dialogo), titulo);
    gtk_dialog_run(GTK_DIALOG(dialogo));
    gtk_widget_destroy(dialogo);
}

static char *leerTexto(GtkWidget *entrada) {
    char *texto = g_strdup(gtk_entry_get_text(GTK_ENTRY(entrada)));
    g_strstrip(texto);
    return texto;
}

static void agregarColumna(GtkTreeView *vista, const char *titulo,
                           int columna, int ancho) {
    GtkCellRenderer *renderizador = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *vista_columna = gtk_tree_view_column_new_with_attributes(
        titulo, renderizador, "text", columna, NULL);
    gtk_tree_view_column_set_resizable(vista_columna, TRUE);
    gtk_tree_view_column_set_sizing(vista_columna, GTK_TREE_VIEW_COLUMN_FIXED);
    gtk_tree_view_column_set_fixed_width(vista_columna, ancho);
    gtk_tree_view_append_column(vista, vista_columna);
}

static GtkWidget *crearVista(GtkListStore *modelo, const char **titulos,
                             const int *columnas, const int *anchos,
                             int cantidad) {
    GtkWidget *vista = gtk_tree_view_new_with_model(GTK_TREE_MODEL(modelo));
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(vista), TRUE);
    gtk_tree_view_set_enable_search(GTK_TREE_VIEW(vista), TRUE);
    for (int i = 0; i < cantidad; i++) {
        agregarColumna(GTK_TREE_VIEW(vista), titulos[i], columnas[i], anchos[i]);
    }
    return vista;
}

static GtkWidget *crearTabla(GtkWidget *vista) {
    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scroll), vista);
    gtk_widget_set_vexpand(scroll, TRUE);
    return scroll;
}

static void agregarEncabezado(GtkWidget *caja, const char *titulo,
                              const char *subtitulo) {
    GtkWidget *titulo_label = gtk_label_new(titulo);
    GtkWidget *subtitulo_label = gtk_label_new(subtitulo);
    gtk_widget_set_halign(titulo_label, GTK_ALIGN_START);
    gtk_widget_set_halign(subtitulo_label, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(titulo_label), "titulo-seccion");
    gtk_style_context_add_class(gtk_widget_get_style_context(subtitulo_label), "subtitulo");
    gtk_box_pack_start(GTK_BOX(caja), titulo_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(caja), subtitulo_label, FALSE, FALSE, 0);
}

static void actualizarCarreras(AppState *app) {
    GtkTreeIter iter;
    app->total_carreras = cargarCarreras(app->carreras, MAX_REGISTROS);
    gtk_list_store_clear(app->career_store);
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(app->student_career));

    for (int i = 0; i < app->total_carreras; i++) {
        gchar id[16];
        g_snprintf(id, sizeof(id), "%d", app->carreras[i].ID);
        gtk_list_store_append(app->career_store, &iter);
        gtk_list_store_set(app->career_store, &iter,
                           COLUMNA_ID, app->carreras[i].ID,
                           COLUMNA_NOMBRE, app->carreras[i].nombre, -1);
        gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(app->student_career),
                                  id, app->carreras[i].nombre);
    }
}

static const char *nombreCarrera(AppState *app, int id) {
    for (int i = 0; i < app->total_carreras; i++) {
        if (app->carreras[i].ID == id) {
            return app->carreras[i].nombre;
        }
    }
    return "Sin carrera asignada";
}

static void actualizarEstudiantes(AppState *app) {
    Estudiante estudiantes[MAX_REGISTROS];
    GtkTreeIter iter;
    int total = cargarEstudiantes(estudiantes, MAX_REGISTROS);
    gtk_list_store_clear(app->student_store);

    for (int i = 0; i < total; i++) {
        gtk_list_store_append(app->student_store, &iter);
        gtk_list_store_set(app->student_store, &iter,
                           COLUMNA_ID, estudiantes[i].ID,
                           COLUMNA_NOMBRE, estudiantes[i].nombre,
                           COLUMNA_EDAD, estudiantes[i].edad,
                           COLUMNA_CARRERA,
                           nombreCarrera(app, estudiantes[i].idCarrera), -1);
    }
}

static void actualizarMaterias(AppState *app) {
    Materia materias[MAX_REGISTROS];
    GtkTreeIter iter;
    int total = cargarMaterias(materias, MAX_REGISTROS);
    gtk_list_store_clear(app->subject_store);

    for (int i = 0; i < total; i++) {
        gtk_list_store_append(app->subject_store, &iter);
        gtk_list_store_set(app->subject_store, &iter,
                           COLUMNA_ID, materias[i].ID,
                           COLUMNA_NOMBRE, materias[i].nombre,
                           COLUMNA_CREDITOS, materias[i].creditos, -1);
    }
}

static void actualizarTodo(AppState *app) {
    actualizarCarreras(app);
    actualizarEstudiantes(app);
    actualizarMaterias(app);
}

static void alSeleccionarCarrera(GtkTreeSelection *seleccion, gpointer datos) {
    AppState *app = datos;
    GtkTreeModel *modelo;
    GtkTreeIter iter;
    gboolean hay_seleccion = gtk_tree_selection_get_selected(
        seleccion, &modelo, &iter);
    gtk_widget_set_sensitive(app->career_edit, hay_seleccion);

    if (hay_seleccion) {
        gchar *nombre = NULL;
        gtk_tree_model_get(modelo, &iter, COLUMNA_NOMBRE, &nombre, -1);
        gtk_entry_set_text(GTK_ENTRY(app->career_name), nombre != NULL ? nombre : "");
        g_free(nombre);
    }
}

static void alCrearCarrera(GtkButton *boton, gpointer datos) {
    AppState *app = datos;
    Carrera carrera = {0};
    char *nombre = leerTexto(app->career_name);
    (void)boton;

    if (*nombre == '\0') {
        g_free(nombre);
        mostrarMensaje(app, GTK_MESSAGE_WARNING, "Dato requerido",
                       "Escribe el nombre de la carrera.");
        return;
    }
    g_strlcpy(carrera.nombre, nombre, sizeof(carrera.nombre));
    g_free(nombre);

    if (!guardarCarrera(&carrera)) {
        mostrarMensaje(app, GTK_MESSAGE_ERROR, "No se pudo guardar",
                       "No se pudo guardar la carrera. Comprueba que haya espacio (máximo 10) y permisos de escritura.");
        return;
    }
    gtk_entry_set_text(GTK_ENTRY(app->career_name), "");
    actualizarTodo(app);
    mostrarMensaje(app, GTK_MESSAGE_INFO, "Carrera creada",
                   "La carrera se guardó correctamente.");
}

static void alEditarCarrera(GtkButton *boton, gpointer datos) {
    AppState *app = datos;
    GtkTreeSelection *seleccion = gtk_tree_view_get_selection(
        GTK_TREE_VIEW(app->career_view));
    GtkTreeModel *modelo;
    GtkTreeIter iter;
    Carrera carrera;
    char *nombre = leerTexto(app->career_name);
    int id;
    (void)boton;

    if (*nombre == '\0') {
        g_free(nombre);
        mostrarMensaje(app, GTK_MESSAGE_WARNING, "Dato requerido",
                       "Escribe el nuevo nombre de la carrera.");
        return;
    }
    if (!gtk_tree_selection_get_selected(seleccion, &modelo, &iter)) {
        g_free(nombre);
        return;
    }
    gtk_tree_model_get(modelo, &iter, COLUMNA_ID, &id, -1);
    for (int i = 0; i < app->total_carreras; i++) {
        if (app->carreras[i].ID == id) {
            carrera = app->carreras[i];
            g_strlcpy(carrera.nombre, nombre, sizeof(carrera.nombre));
            if (actualizarCarrera(&carrera)) {
                gtk_entry_set_text(GTK_ENTRY(app->career_name), "");
                actualizarTodo(app);
                mostrarMensaje(app, GTK_MESSAGE_INFO, "Carrera actualizada",
                               "El nombre de la carrera se actualizó correctamente.");
            } else {
                mostrarMensaje(app, GTK_MESSAGE_ERROR, "No se pudo actualizar",
                               "No se pudo actualizar la carrera en el archivo de datos.");
            }
            break;
        }
    }
    g_free(nombre);
}

static void alCrearEstudiante(GtkButton *boton, gpointer datos) {
    AppState *app = datos;
    Estudiante estudiante = {0};
    char *nombre = leerTexto(app->student_name);
    const gchar *id_carrera = gtk_combo_box_get_active_id(
        GTK_COMBO_BOX(app->student_career));
    (void)boton;

    if (*nombre == '\0') {
        g_free(nombre);
        mostrarMensaje(app, GTK_MESSAGE_WARNING, "Dato requerido",
                       "Escribe el nombre del estudiante.");
        return;
    }
    if (id_carrera == NULL) {
        g_free(nombre);
        mostrarMensaje(app, GTK_MESSAGE_WARNING, "Carrera requerida",
                       "Primero crea una carrera y selecciónala para el estudiante.");
        return;
    }

    g_strlcpy(estudiante.nombre, nombre, sizeof(estudiante.nombre));
    g_free(nombre);
    estudiante.edad = gtk_spin_button_get_value_as_int(
        GTK_SPIN_BUTTON(app->student_age));
    estudiante.idCarrera = (int)g_ascii_strtoll(id_carrera, NULL, 10);

    if (!guardarEstudiante(&estudiante)) {
        mostrarMensaje(app, GTK_MESSAGE_ERROR, "No se pudo guardar",
                       "No se pudo guardar el estudiante. Comprueba el límite de 10 registros y los permisos de escritura.");
        return;
    }
    gtk_entry_set_text(GTK_ENTRY(app->student_name), "");
    actualizarEstudiantes(app);
    mostrarMensaje(app, GTK_MESSAGE_INFO, "Estudiante creado",
                   "El estudiante se guardó correctamente.");
}

static void alCrearMateria(GtkButton *boton, gpointer datos) {
    AppState *app = datos;
    Materia materia = {0};
    char *nombre = leerTexto(app->subject_name);
    (void)boton;

    if (*nombre == '\0') {
        g_free(nombre);
        mostrarMensaje(app, GTK_MESSAGE_WARNING, "Dato requerido",
                       "Escribe el nombre de la materia.");
        return;
    }
    g_strlcpy(materia.nombre, nombre, sizeof(materia.nombre));
    g_free(nombre);
    materia.creditos = gtk_spin_button_get_value_as_int(
        GTK_SPIN_BUTTON(app->subject_credits));

    if (!guardarMateria(&materia)) {
        mostrarMensaje(app, GTK_MESSAGE_ERROR, "No se pudo guardar",
                       "No se pudo guardar la materia. Comprueba el límite de 10 registros y los permisos de escritura.");
        return;
    }
    gtk_entry_set_text(GTK_ENTRY(app->subject_name), "");
    actualizarMaterias(app);
    mostrarMensaje(app, GTK_MESSAGE_INFO, "Materia creada",
                   "La materia se guardó correctamente.");
}

static GtkWidget *crearPaginaCarreras(AppState *app) {
    const char *titulos[] = {"ID", "Nombre"};
    const int columnas[] = {COLUMNA_ID, COLUMNA_NOMBRE};
    const int anchos[] = {80, 260};
    GtkWidget *pagina = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget *formulario = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *agregar = gtk_button_new_with_label("Crear carrera");
    GtkWidget *editar = gtk_button_new_with_label("Guardar cambios");

    gtk_widget_set_margin_start(pagina, 24);
    gtk_widget_set_margin_end(pagina, 24);
    gtk_widget_set_margin_top(pagina, 22);
    gtk_widget_set_margin_bottom(pagina, 22);
    agregarEncabezado(pagina, "Carreras", "Crea y actualiza las carreras disponibles.");
    app->career_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->career_name), "Nombre de la carrera");
    gtk_widget_set_hexpand(app->career_name, TRUE);
    gtk_box_pack_start(GTK_BOX(formulario), app->career_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), agregar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), editar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pagina), formulario, FALSE, FALSE, 0);

    app->career_store = gtk_list_store_new(2, G_TYPE_INT, G_TYPE_STRING);
    app->career_view = crearVista(app->career_store, titulos, columnas, anchos, 2);
    gtk_box_pack_start(GTK_BOX(pagina), crearTabla(app->career_view), TRUE, TRUE, 0);
    app->career_edit = editar;
    gtk_widget_set_sensitive(editar, FALSE);

    g_signal_connect(agregar, "clicked", G_CALLBACK(alCrearCarrera), app);
    g_signal_connect(editar, "clicked", G_CALLBACK(alEditarCarrera), app);
    g_signal_connect(gtk_tree_view_get_selection(GTK_TREE_VIEW(app->career_view)),
                     "changed", G_CALLBACK(alSeleccionarCarrera), app);
    return pagina;
}

static GtkWidget *crearPaginaEstudiantes(AppState *app) {
    const char *titulos[] = {"ID", "Nombre", "Edad", "Carrera"};
    const int columnas[] = {COLUMNA_ID, COLUMNA_NOMBRE, COLUMNA_EDAD, COLUMNA_CARRERA};
    const int anchos[] = {70, 220, 80, 220};
    GtkWidget *pagina = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget *formulario = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *agregar = gtk_button_new_with_label("Crear estudiante");
    GtkAdjustment *edad = gtk_adjustment_new(18, 1, 40, 1, 5, 0);

    gtk_widget_set_margin_start(pagina, 24);
    gtk_widget_set_margin_end(pagina, 24);
    gtk_widget_set_margin_top(pagina, 22);
    gtk_widget_set_margin_bottom(pagina, 22);
    agregarEncabezado(pagina, "Estudiantes", "Registra estudiantes y asígnales una carrera.");
    app->student_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->student_name), "Nombre del estudiante");
    gtk_widget_set_hexpand(app->student_name, TRUE);
    app->student_age = gtk_spin_button_new(edad, 1, 0);
    app->student_career = gtk_combo_box_text_new();
    gtk_widget_set_size_request(app->student_career, 200, -1);
    gtk_box_pack_start(GTK_BOX(formulario), app->student_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), app->student_age, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), app->student_career, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), agregar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pagina), formulario, FALSE, FALSE, 0);

    app->student_store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING,
                                             G_TYPE_INT, G_TYPE_STRING);
    GtkWidget *vista = crearVista(app->student_store, titulos, columnas, anchos, 4);
    gtk_box_pack_start(GTK_BOX(pagina), crearTabla(vista), TRUE, TRUE, 0);
    g_signal_connect(agregar, "clicked", G_CALLBACK(alCrearEstudiante), app);
    return pagina;
}

static GtkWidget *crearPaginaMaterias(AppState *app) {
    const char *titulos[] = {"ID", "Nombre", "Créditos"};
    const int columnas[] = {COLUMNA_ID, COLUMNA_NOMBRE, COLUMNA_CREDITOS};
    const int anchos[] = {80, 260, 100};
    GtkWidget *pagina = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget *formulario = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *agregar = gtk_button_new_with_label("Crear materia");
    GtkAdjustment *creditos = gtk_adjustment_new(1, 1, 4, 1, 1, 0);

    gtk_widget_set_margin_start(pagina, 24);
    gtk_widget_set_margin_end(pagina, 24);
    gtk_widget_set_margin_top(pagina, 22);
    gtk_widget_set_margin_bottom(pagina, 22);
    agregarEncabezado(pagina, "Materias", "Administra las materias y su número de créditos.");
    app->subject_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(app->subject_name), "Nombre de la materia");
    gtk_widget_set_hexpand(app->subject_name, TRUE);
    app->subject_credits = gtk_spin_button_new(creditos, 1, 0);
    gtk_box_pack_start(GTK_BOX(formulario), app->subject_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), app->subject_credits, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(formulario), agregar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(pagina), formulario, FALSE, FALSE, 0);

    app->subject_store = gtk_list_store_new(3, G_TYPE_INT, G_TYPE_STRING, G_TYPE_INT);
    GtkWidget *vista = crearVista(app->subject_store, titulos, columnas, anchos, 3);
    gtk_box_pack_start(GTK_BOX(pagina), crearTabla(vista), TRUE, TRUE, 0);
    g_signal_connect(agregar, "clicked", G_CALLBACK(alCrearMateria), app);
    return pagina;
}

static void aplicarEstilos(void) {
    GtkCssProvider *estilos = gtk_css_provider_new();
    const char *css =
        "window { background: #f3f6fb; }"
        ".titulo-seccion { font-size: 24px; font-weight: 700; color: #17243a; }"
        ".subtitulo { color: #65748b; }"
        "treeview { background: #ffffff; }"
        "notebook > header { background: #ffffff; }"
        "button { padding: 7px 12px; }";
    gtk_css_provider_load_from_data(estilos, css, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(), GTK_STYLE_PROVIDER(estilos),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(estilos);
}

static void liberarEstado(gpointer datos) {
    AppState *app = datos;
    g_clear_object(&app->career_store);
    g_clear_object(&app->student_store);
    g_clear_object(&app->subject_store);
    g_free(app);
}

static void activar(GtkApplication *aplicacion, gpointer datos) {
    AppState *app = g_new0(AppState, 1);
    GtkWidget *notebook = gtk_notebook_new();
    GtkWidget *header = gtk_header_bar_new();
    (void)datos;

    app->window = gtk_application_window_new(aplicacion);
    gtk_window_set_title(GTK_WINDOW(app->window), "Gestor Académico");
    gtk_window_set_default_size(GTK_WINDOW(app->window), 960, 640);
    gtk_window_set_titlebar(GTK_WINDOW(app->window), header);
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "Gestor Académico");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), crearPaginaCarreras(app),
                             gtk_label_new("Carreras"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), crearPaginaEstudiantes(app),
                             gtk_label_new("Estudiantes"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), crearPaginaMaterias(app),
                             gtk_label_new("Materias"));
    gtk_container_add(GTK_CONTAINER(app->window), notebook);
    g_object_set_data_full(G_OBJECT(app->window), "app-state", app, liberarEstado);
    aplicarEstilos();
    actualizarTodo(app);
    gtk_widget_show_all(app->window);
}

int main(int argc, char *argv[]) {
    GtkApplication *aplicacion = gtk_application_new(
        "org.semana1234.gestoracademico", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(aplicacion, "activate", G_CALLBACK(activar), NULL);
    int estado = g_application_run(G_APPLICATION(aplicacion), argc, argv);
    g_object_unref(aplicacion);
    return estado;
}