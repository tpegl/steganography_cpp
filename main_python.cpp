//
// Created by countzero on 4/25/23.
//
#include <Python.h>

PyMODINIT_FUNC initexample_module(void)
{
    Py_InitModule3("example_module", NULL, NULL);
}
