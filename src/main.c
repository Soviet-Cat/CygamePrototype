#include <stdio.h>
#include <stdlib.h>
#include <Python.h>

int main(int argc, char* argv[]) {
    Py_Initialize();

    PyObject* os = PyImport_ImportModule("os");
    if (!os) {
        PyErr_Print();
        Py_Finalize();
        return 1;
    }

    PyObject* osEnviron = PyObject_GetAttrString(os, "environ");
    if (!osEnviron) {
        PyErr_Print();
        Py_DECREF(osEnviron);
        Py_Finalize();
        return 1;
    }

    PyObject* key = PyUnicode_FromString("PYGAME_HIDE_SUPPORT_PROMPT");
    PyObject* value = PyUnicode_FromString("1");
    int result = PyObject_SetItem(osEnviron, key, value);
    Py_DECREF(key);
    Py_DECREF(value);
    Py_DECREF(osEnviron);
    Py_DECREF(os);

    if (result != 0) {
        PyErr_Print();
        Py_Finalize();
        return 1;
    }

    PyObject* pygame = PyImport_ImportModule("pygame");
    if (!pygame) {
        PyErr_Print();
        Py_Finalize();
        return 1;
    }

    PyObject* sysPath = PySys_GetObject("path");
    PyObject* path = PyUnicode_FromString("../scripts");
    PyList_Append(sysPath, path);
    Py_DECREF(path);
    PyObject* moduleName = PyUnicode_FromString("main");
    PyObject* module = PyImport_Import(moduleName);
    Py_DECREF(moduleName);

    if (!module) {
        PyErr_Print();
        Py_DECREF(pygame);
        Py_Finalize();
        return 1;
    }

    PyObject* func = PyObject_GetAttrString(module, "main");
    if (func && PyCallable_Check(func)) {
        PyObject* result = PyObject_CallObject(func, NULL);
        Py_XDECREF(result);
        Py_XDECREF(func);
    } else {
        printf("Function 'main' not found or not callble.\n");
    }

    Py_DECREF(module);
    Py_DECREF(pygame);
    Py_Finalize();
    return 0;
}