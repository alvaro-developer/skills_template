#include <ros/ros.h>
#include <moveit/move_group_interface/move_group_interface.h>
#include <moveit/planning_scene_interface/planning_scene_interface.h>

int main(int argc, char** argv) {
    ros::init(argc, argv, "collision_check_node");
    ros::NodeHandle node_handle;

    // Configurar el grupo de movimiento
    moveit::planning_interface::MoveGroupInterface move_group("agv_robot");

    // Obtener la interfaz de la escena de planificación
    moveit::planning_interface::PlanningSceneInterface planning_scene_interface;

    // Crear un objeto de escena
    moveit_msgs::CollisionObject collision_object;
    collision_object.header.frame_id = move_group.getPlanningFrame();

    // Agregar geometría a la escena (puedes personalizar según tus modelos)
    // ...

    // Agregar el objeto a la escena
    planning_scene_interface.applyCollisionObject(collision_object);

    // Verificar la colisión entre dos modelos de robot
    collision_detection::CollisionRequest collision_request;
    collision_detection::CollisionResult collision_result;
    planning_scene_interface.checkCollision(collision_request, collision_result);

    if (collision_result.collision)
        ROS_INFO("Los modelos de robot se intersectan.");
    else
        ROS_INFO("Los modelos de robot no se intersectan.");

    ros::shutdown();
    return 0;
}