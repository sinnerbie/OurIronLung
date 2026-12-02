using UnityEngine.UI;
using UnityEngine;
using System.Collections;

public class GameRules : MonoBehaviour
{
    [Header("Systems")]
    [SerializeField] GenerateMapTexture map;
    [SerializeField] PlayerMovement player;
    [SerializeField] ArduinoSerialReadWrite ard;
    [Header("UI")]
    [SerializeField] Button[] buttons;
    [SerializeField] Text msgWindow;

    IEnumerator gameRoutine;

    public void StartGame()
    {
        for (int i = 0; i < buttons.Length; i++)
            buttons[i].interactable = false;
        gameRoutine = SetupGame();
        StartCoroutine(gameRoutine);
    }

    IEnumerator SetupGame()
    {
        if (!ard.canRead) ard.StartReading();
        yield return new WaitForSeconds(5);
        player.StartUpdatingScreen();
        player.usingTemps = false;
        yield return new WaitForSeconds(1);
        msgWindow.text = "=Game Running= \n Look for the <color=yellow>goal</color>";
        StopCoroutine(gameRoutine);
    }

    IEnumerator EndGame()
    {
        player.usingTemps = true;
        yield return new WaitForSeconds(10);
        player.StopUpdatingScreen();
        yield return new WaitForSeconds(1);
        if (!ard.canRead) ard.StopReading();
        yield return new WaitForSeconds(5);
        msgWindow.text = "Play Game?";
        for (int i = 0; i < buttons.Length; i++)
            buttons[i].interactable = true;
        StopCoroutine(gameRoutine);
    }

    private void OnTriggerEnter(Collider other)
    {
        if (other.CompareTag("Goal"))
        {
            msgWindow.text = "<color=yellow>=Goal</color> Found= \n YOU WON!";
            gameRoutine = EndGame();
            StartCoroutine(gameRoutine);
        }
    }

    public void ChangeStartAndGoal()
    {
        map.NewPositions();
    }

    public void ApplyNewMapDimentions()
    {
        map.NewMap();
    }
}
