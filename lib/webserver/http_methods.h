#pragma once
#include "string.h"

#define HTTP_GET "GET"
#define HTTP_POST "POST"
#define HTTP_PUT "PUT"
#define HTTP_DELETE "DELETE"

/**
 * @brief Tests if an input method matches the expected one.
 * @param actual string: The actual method to test.
 * @param expected string: The expected method.
 * @returns true if both methods are matching.
 * @returns false if methods are mismatching.
 */
#define IS_METHOD(actual, expected) strcmp(expected, actual) == 0

/**
 * @brief Tests if input method is of type HTTP_GET
 * @param method string: A method string to test.
 */
#define IS_HTTP_GET(method) IS_METHOD(method, HTTP_GET)

/**
 * @brief Tests if input method is of type HTTP_POST
 * @param method string: A method string to test.
 */
#define IS_HTTP_POST(method) IS_METHOD(method, HTTP_POST)

/**
 * @brief Tests if input method is of type HTTP_PUT
 * @param method string: A method string to test.
 */
#define IS_HTTP_PUT(method) IS_METHOD(method, HTTP_PUT)

/**
 * @brief Tests if input method is of type HTTP_DELETE
 * @param method string: A method string to test.
 */
#define IS_HTTP_DELETE(method) IS_METHOD(method, HTTP_DELETE)