using UnityEngine;
using UnityEngine.UI;
using System.Collections;

public class CameraManager : MonoBehaviour
{
    public RawImage cameraDisplay;
    public ImageProcessor imageProcessor;
    
    private WebCamTexture webCamTexture;

    void Start()
    {
        StartCoroutine(InitializeCamera());
    }

    private IEnumerator InitializeCamera()
    {
        yield return Application.RequestUserAuthorization(UserAuthorization.WebCam);

        if (Application.HasUserAuthorization(UserAuthorization.WebCam))
        {
            WebCamDevice[] devices = WebCamTexture.devices;
            if (devices.Length > 0)
            {
                string cameraName = devices[0].name;
                for (int i = 0; i < devices.Length; i++)
                {
                    if (!devices[i].isFrontFacing)
                    {
                        cameraName = devices[i].name;
                        break;
                    }
                }

                webCamTexture = new WebCamTexture(cameraName);
                cameraDisplay.texture = webCamTexture;
                webCamTexture.Play();
            }
        }
        else
        {
            Debug.LogError("Permission caméra refusée par l'utilisateur.");
        }
    }

    public void CaptureAndProcess()
    {
        if (webCamTexture == null || !webCamTexture.isPlaying) return;

        Texture2D photo = new Texture2D(webCamTexture.width, webCamTexture.height, TextureFormat.RGB24, false);

        photo.SetPixels(webCamTexture.GetPixels());
        photo.Apply();
       
        webCamTexture.Stop();

        imageProcessor.ApplyRetroFilter(photo);

        cameraDisplay.texture = photo;
    }
}
