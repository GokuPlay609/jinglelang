#include "interpreter.h"
#include <iostream>
#include <cmath>

#include "interpreter.h"
#include <iostream>
#include <cmath>

Interpreter::Interpreter() {
    scene = std::make_shared<HittableList>();

    // build_snowman(x, y, z)
    std::shared_ptr<Callable> buildSnowman = std::make_shared<NativeFunction>("build_snowman", 3, 
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            double x = std::any_cast<double>(args[0]);
            double y = std::any_cast<double>(args[1]);
            double z = std::any_cast<double>(args[2]);
            
            // Base
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y, z), 0.5, Vector3(1, 1, 1)));
            // Middle
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y + 0.6, z), 0.35, Vector3(1, 1, 1)));
            // Head
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y + 1.1, z), 0.25, Vector3(1, 1, 1)));
            
            return nullptr;
        }
    );
    environment.define("build_snowman", buildSnowman);
    
    // decorate_tree(x, y, z)
    std::shared_ptr<Callable> decorateTree = std::make_shared<NativeFunction>("decorate_tree", 3,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            double x = std::any_cast<double>(args[0]);
            double y = std::any_cast<double>(args[1]);
            double z = std::any_cast<double>(args[2]);
            
            // Simplified tree as stacked green spheres
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y, z), 0.6, Vector3(0.1, 0.5, 0.1)));
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y+0.5, z), 0.5, Vector3(0.1, 0.6, 0.1)));
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y+0.9, z), 0.4, Vector3(0.1, 0.7, 0.1)));
            interp.scene->add(std::make_shared<Sphere>(Vector3(x, y+1.2, z), 0.2, Vector3(1.0, 1.0, 0.0))); // Star on top
            return nullptr;
        }
    );
    environment.define("decorate_tree", decorateTree);

    // wrap_gift(x, y, z, size)
    std::shared_ptr<Callable> wrapGift = std::make_shared<NativeFunction>("wrap_gift", 4,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            double x = std::any_cast<double>(args[0]);
            double y = std::any_cast<double>(args[1]);
            double z = std::any_cast<double>(args[2]);
            double s = std::any_cast<double>(args[3]);
            
            // Random-ish color for gift
            interp.scene->add(std::make_shared<Cube>(Vector3(x, y, z), s, Vector3::random()));
            return nullptr;
        }
    );
    environment.define("wrap_gift", wrapGift);

    // capture_magic("filename.png")
    std::shared_ptr<Callable> captureMagic = std::make_shared<NativeFunction>("capture_magic", 1,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            std::string filename = std::any_cast<std::string>(args[0]);
            std::cout << "Capturing magic to: " << filename << "..." << std::endl;
            interp.renderer.render(*interp.scene, filename);
            std::cout << "Magic captured in " << filename << "!" << std::endl;
            return nullptr;
        }
    );
    environment.define("capture_magic", captureMagic);

    // open_sleigh_window()
    std::shared_ptr<Callable> openSleighWindow = std::make_shared<NativeFunction>("open_sleigh_window", 0,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            (void)args; // unused
            std::cout << "Opening the Sleigh View..." << std::endl;
            interp.renderer.open_window(*interp.scene);
            return nullptr;
        }
    );
    environment.define("open_sleigh_window", openSleighWindow);

    // start_toy()
    std::shared_ptr<Callable> startToy = std::make_shared<NativeFunction>("start_toy", 0,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            (void)args;
            std::cout << "Starting a new toy construction..." << std::endl;
            interp.pendingMesh = std::make_shared<Mesh>();
            return nullptr;
        }
    );
    environment.define("start_toy", startToy);

    // add_star(x, y, z)
    std::shared_ptr<Callable> addStar = std::make_shared<NativeFunction>("add_star", 3,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            double x = std::any_cast<double>(args[0]);
            double y = std::any_cast<double>(args[1]);
            double z = std::any_cast<double>(args[2]);
            
            if (interp.pendingMesh) {
                interp.pendingMesh->add_vertex(Vector3(x, y, z));
            } else {
                throw std::runtime_error("Must call start_toy() before adding stars!");
            }
            return nullptr;
        }
    );
    environment.define("add_star", addStar);

    // connect_stars(i1, i2, i3)
    std::shared_ptr<Callable> connectStars = std::make_shared<NativeFunction>("connect_stars", 3,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            int i0 = static_cast<int>(std::any_cast<double>(args[0]));
            int i1 = static_cast<int>(std::any_cast<double>(args[1]));
            int i2 = static_cast<int>(std::any_cast<double>(args[2]));
            
            if (interp.pendingMesh) {
                interp.pendingMesh->add_triangle(i0, i1, i2);
            } else {
                throw std::runtime_error("Must call start_toy() before connecting stars!");
            }
            return nullptr;
        }
    );
    environment.define("connect_stars", connectStars);

    // finish_toy()
    std::shared_ptr<Callable> finishToy = std::make_shared<NativeFunction>("finish_toy", 0,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            (void)args;
            if (interp.pendingMesh) {
                std::cout << "Toy finished and added to workshop!" << std::endl;
                interp.scene->add(interp.pendingMesh);
                interp.pendingMesh = nullptr;
            } else {
                throw std::runtime_error("No toy to finish!");
            }
            return nullptr;
        }
    );
    environment.define("finish_toy", finishToy);

    // export_sleigh("filename.obj")
    std::shared_ptr<Callable> exportSleigh = std::make_shared<NativeFunction>("export_sleigh", 1,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            std::string filename = std::any_cast<std::string>(args[0]);
            std::cout << "Loading Sleigh with 3D models to: " << filename << "..." << std::endl;
            interp.renderer.export_obj(*interp.scene, filename);
            std::cout << "Sleigh loaded! Export complete." << std::endl;
            return nullptr;
        }
    );
    environment.define("export_sleigh", exportSleigh);

    // --- V4: Control Room Commands ---

    // set_sleigh_speed(speed)
    std::shared_ptr<Callable> setSpeed = std::make_shared<NativeFunction>("set_sleigh_speed", 1,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            interp.renderer.config.movementSpeed = std::any_cast<double>(args[0]);
            return nullptr;
        }
    );
    environment.define("set_sleigh_speed", setSpeed);

    // set_reindeer_sensitivity(sensitivity)
    std::shared_ptr<Callable> setSens = std::make_shared<NativeFunction>("set_reindeer_sensitivity", 1,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            interp.renderer.config.mouseSensitivity = std::any_cast<double>(args[0]);
            return nullptr;
        }
    );
    environment.define("set_reindeer_sensitivity", setSens);

    // teleport_sleigh(x, y, z)
    std::shared_ptr<Callable> teleport = std::make_shared<NativeFunction>("teleport_sleigh", 3,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            double x = std::any_cast<double>(args[0]);
            double y = std::any_cast<double>(args[1]);
            double z = std::any_cast<double>(args[2]);
            interp.renderer.camera.position = Vector3(x, y, z);
            return nullptr;
        }
    );
    environment.define("teleport_sleigh", teleport);
    
    // set_sleigh_window_size(width, height)
    std::shared_ptr<Callable> setWinSize = std::make_shared<NativeFunction>("set_sleigh_window_size", 2,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            interp.renderer.config.windowWidth = static_cast<int>(std::any_cast<double>(args[0]));
            interp.renderer.config.windowHeight = static_cast<int>(std::any_cast<double>(args[1]));
            return nullptr;
        }
    );
    environment.define("set_sleigh_window_size", setWinSize);

    // set_sky_color(r, g, b) - range [0, 1]
    std::shared_ptr<Callable> setSky = std::make_shared<NativeFunction>("set_sky_color", 3,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            double r = std::any_cast<double>(args[0]);
            double g = std::any_cast<double>(args[1]);
            double b = std::any_cast<double>(args[2]);
            interp.renderer.config.skyColor = Vector3(r, g, b);
            return nullptr;
        }
    );
    environment.define("set_sky_color", setSky);

    // set_fov(fov)
    std::shared_ptr<Callable> setFov = std::make_shared<NativeFunction>("set_fov", 1,
        [](Interpreter& interp, const std::vector<std::any>& args) -> std::any {
            interp.renderer.config.fov = std::any_cast<double>(args[0]);
            return nullptr;
        }
    );
    environment.define("set_fov", setFov);
}

void Interpreter::interpret(const std::vector<std::unique_ptr<Stmt>>& statements) {
    try {
        for (const auto& stmt : statements) {
            execute(*stmt);
        }
    } catch (const std::exception& e) {
        std::cerr << "Santa Error: " << e.what() << std::endl;
    }
}

void Interpreter::execute(const Stmt& stmt) {
    stmt.accept(*this);
}

std::any Interpreter::evaluate(const Expr& expr) {
    expr.accept(*this);
    return lastValue;
}

void Interpreter::visitExpressionStmt(const Stmt& stmt) {
    evaluate(*static_cast<const ExpressionStmt&>(stmt).expression);
}

void Interpreter::visitSayHoStmt(const Stmt& stmt) {
    std::any value = evaluate(*static_cast<const SayHoStmt&>(stmt).expression);
    std::cout << stringify(value) << std::endl;
}

void Interpreter::visitGiftStmt(const Stmt& stmt) {
    std::any value = nullptr;
    if (static_cast<const GiftStmt&>(stmt).initializer != nullptr) {
        value = evaluate(*static_cast<const GiftStmt&>(stmt).initializer);
    }
    environment.define(static_cast<const GiftStmt&>(stmt).name.literal, value);
}

void Interpreter::visitBinaryExpr(const Expr& expr) {
    const auto& bExpr = static_cast<const BinaryExpr&>(expr);
    std::any left = evaluate(*bExpr.left);
    std::any right = evaluate(*bExpr.right);

    // Simple number math for now
    // In a real generic language we'd do type checking. 
    // Assuming everything is a double for numbers.
    
    // Helper lambda for double extraction
    auto toDouble = [](std::any val) -> double {
        if (val.type() == typeid(double)) return std::any_cast<double>(val);
        if (val.type() == typeid(int)) return static_cast<double>(std::any_cast<int>(val));
        try {
            return std::stod(std::any_cast<std::string>(val));
        } catch (...) { return 0.0; }
    };

    double l = toDouble(left);
    double r = toDouble(right);

    switch (bExpr.op.type) {
        case TokenType::MINUS: lastValue = l - r; break;
        case TokenType::SLASH: lastValue = l / r; break;
        case TokenType::STAR: lastValue = l * r; break;
        case TokenType::PLUS: 
            if (left.type() == typeid(std::string) || right.type() == typeid(std::string)) {
                lastValue = stringify(left) + stringify(right);
            } else {
                lastValue = l + r;
            }
            break;
        default: break;
    }
}

void Interpreter::visitGroupingExpr(const Expr& expr) {
    evaluate(*static_cast<const GroupingExpr&>(expr).expression);
}

void Interpreter::visitLiteralExpr(const Expr& expr) {
    std::string val = static_cast<const LiteralExpr&>(expr).value;
    // Try to parse as number
    try {
        if (val.find('"') == std::string::npos) { // No quotes, maybe number
             // Basic heuristic, if it contains digits
             bool allDigit = true;
             for (char c : val) if (!isdigit(c) && c != '.') allDigit = false;
             if (allDigit && !val.empty()) {
                 lastValue = std::stod(val);
                 return;
             }
        }
    } catch (...) {}
    
    lastValue = val;
}

void Interpreter::visitVariableExpr(const Expr& expr) {
    lastValue = environment.get(static_cast<const VariableExpr&>(expr).name.literal);
}

bool Interpreter::isTruthy(const std::any& object) {
    if (!object.has_value()) return false; // nil
    // Could add boolean types
    return true;
}

std::string Interpreter::stringify(const std::any& object) {
    if (!object.has_value()) return "nil";
    if (object.type() == typeid(double)) return std::to_string(std::any_cast<double>(object));
    if (object.type() == typeid(int)) return std::to_string(std::any_cast<int>(object));
    if (object.type() == typeid(std::string)) return std::any_cast<std::string>(object);
    return "[Object]";
}

void Interpreter::visitCallExpr(const Expr& expr) {
    const auto& callExpr = static_cast<const CallExpr&>(expr);
    std::any callee = evaluate(*callExpr.callee);

    std::vector<std::any> arguments;
    for (const auto& arg : callExpr.arguments) {
        arguments.push_back(evaluate(*arg));
    }

    // Check if callee is a Callable pointer
    if (callee.type() == typeid(std::shared_ptr<Callable>)) {
        auto function = std::any_cast<std::shared_ptr<Callable>>(callee);
        if (arguments.size() != (size_t)function->arity()) {
             throw std::runtime_error("Expected " + std::to_string(function->arity()) + " arguments but got " + std::to_string(arguments.size()) + ".");
        }
        lastValue = function->call(*this, arguments);
    } else {
        throw std::runtime_error("Can only call functions and classes.");
    }
}
