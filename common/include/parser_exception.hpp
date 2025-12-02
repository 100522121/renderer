#ifndef PARSER_EXCEPTION_HPP_
#define PARSER_EXCEPTION_HPP_

#include <stdexcept>
#include <string>

class ParserExcep : public std::runtime_error {
  // Error genérico del parser
public:
  ParserExcep(std::string const & message) : std::runtime_error(message) { }  // El constructor
};

class OpenExcep : public ParserExcep {
  // Error de apertura de fichero, no daban mensaje en el documento asi que este es el que decidí
public:
  OpenExcep(std::string const & filename) : ParserExcep("Error: Unable to open file" + filename) { }
};

class unknownEntity : public ParserExcep {
  // Error de entidad desconocida ej: triangulo
public:
  unknownEntity(std::string const & entity)
      : ParserExcep("Error: Unknown scene entity: " + entity) { }
};

class LittleParameters : public ParserExcep {
  // Error por numero invalido de parámetros, info insuficiente
public:
  LittleParameters(std::string const & element, std::string const & line)
      : ParserExcep("Error: Invalid " + element + "parameters\nLine: " + "\"" + line + "\"") { }
};

class ExcessiveParameters : public ParserExcep {
  // Error por numero invalido de parámetros, info extra
public:
  ExcessiveParameters(std::string const & element, std::string const & line,
                      std::string const & extra)
      : ParserExcep(
            "Error: Extra data after configuration value for key: [" +  // VSCode me está separando
                                                                        // las lineas
            element + ":]" + "\nExtra: \"" + extra + "\"" + "\nLine: \"" + line + "\"") { }
};

class InvalidParameters : public ParserExcep {
  // Error por numero invalido de parámetros, por definición
public:
  InvalidParameters(std::string const & element, std::string const & line)
      : ParserExcep("Error: Invalid " + element + "parameters\nLine: " + "\"" + line + "\"") { }
};

class RepeatedName : public ParserExcep {
  // Error por numero invalido de parámetros, por definición
public:
  RepeatedName(std::string const & name, std::string const & line)
      : ParserExcep("Error: Material with name [" +  // VSCode me está separando las lineas
                    name + "] already exists\nLine: " + "\"" + line + "\"") { }
};

class MissingMaterial : public ParserExcep {
  // Error por numero invalido de parámetros, por definición
public:
  MissingMaterial(std::string const & name, std::string const & line)
      : ParserExcep("Error: Material not found: [" +  // VSCode me está separando las lineas
                    name + "]\nLine: " + "\"" + line + "\"") { }
};

#endif
