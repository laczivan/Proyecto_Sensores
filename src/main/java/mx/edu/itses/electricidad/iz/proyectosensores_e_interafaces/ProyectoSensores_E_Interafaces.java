/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 */

package mx.edu.itses.electricidad.iz.proyectosensores_e_interafaces;

import jssc.SerialPortException;

/**
 *
 * @author zunig
 */
public class ProyectoSensores_E_Interafaces {

    public static void main(String[] args) throws SerialPortException {
        VentanaBloqueo objetoFormulario = new VentanaBloqueo();
        objetoFormulario.setVisible(true);
    }
}
