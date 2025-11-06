#include <Python.h>
#include <stdlib.h>
#include <time.h>

// Function: get_readings(duration, interval)
// Returns: list of tuples [(temp, hum, batt), ...]
static PyObject* get_readings(PyObject *self, PyObject *args) {
    int duration, interval;
    if (!PyArg_ParseTuple(args, "ii", &duration, &interval))
        return NULL;

    int steps = duration / interval;
    if (steps <= 0) steps = 1;

    srand(time(NULL));
    PyObject *list = PyList_New(0);

    for (int i = 0; i < steps; i++) {
        int temp = 20 + rand() % 11;   // 20–30
        int hum  = 40 + rand() % 21;   // 40–60
        int batt = 60 + rand() % 41;   // 60–100

        PyObject *tuple = Py_BuildValue("(iii)", temp, hum, batt);
        PyList_Append(list, tuple);
        Py_DECREF(tuple);
    }

    return list;
}

// Module method table
static PyMethodDef IoTMethods[] = {
    {"get_readings", get_readings, METH_VARARGS,
     "Generate simulated IoT sensor data."},
    {NULL, NULL, 0, NULL}
};

// Module definition
static struct PyModuleDef iotmodule = {
    PyModuleDef_HEAD_INIT,
    "iotmonitor",
    "Simple IoT monitoring extension",
    -1,
    IoTMethods
};

// Initialization
PyMODINIT_FUNC PyInit_iotmonitor(void) {
    return PyModule_Create(&iotmodule);
}
